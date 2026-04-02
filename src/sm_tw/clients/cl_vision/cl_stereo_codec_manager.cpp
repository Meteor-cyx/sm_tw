// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/clients/cl_vision/cl_stereo_codec_manager.hpp"

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <ctime>
#include <fcntl.h>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <thread>
#include <vector>

#include <sys/wait.h>
#include <unistd.h>

namespace sm_tw::cl_vision
{

namespace
{
constexpr int kStopSignalWaitMs = 1000;
constexpr int kStopPollMs = 100;
constexpr int kLaunchHealthCheckMs = 400;

std::string getEnvOrEmpty(const char * key)
{
  const char * value = std::getenv(key);
  return value == nullptr ? std::string{} : std::string(value);
}

std::string makeSessionTimestamp()
{
  auto now = std::time(nullptr);
  std::tm local_time{};
#if defined(_WIN32)
  localtime_s(&local_time, &now);
#else
  localtime_r(&now, &local_time);
#endif
  std::ostringstream stream;
  stream << std::put_time(&local_time, "%Y%m%d_%H%M%S");
  return stream.str();
}

std::filesystem::path resolveDefaultLogRoot()
{
  namespace fs = std::filesystem;
  std::error_code ec;

  auto current = fs::current_path(ec);
  if (ec)
  {
    return fs::path("runtime_logs");
  }

  for (auto probe = current; !probe.empty(); probe = probe.parent_path())
  {
    if (fs::exists(probe / "colcon_defaults.yaml", ec) && fs::exists(probe / "src", ec))
    {
      return probe / "runtime_logs";
    }
    if (fs::exists(probe / ".git", ec))
    {
      return probe / "runtime_logs";
    }
    if (probe == probe.root_path())
    {
      break;
    }
  }

  return current / "runtime_logs";
}

void configureCodecChildLogging()
{
  namespace fs = std::filesystem;
  std::error_code ec;

  std::string log_root = getEnvOrEmpty("TANGWEN_LOG_ROOT");
  if (log_root.empty())
  {
    log_root = resolveDefaultLogRoot().string();
  }

  std::string session = getEnvOrEmpty("TANGWEN_LOG_SESSION");
  if (session.empty())
  {
    session = makeSessionTimestamp();
  }

  fs::path codec_dir = fs::path(log_root) / session / "codec";
  fs::path codec_ros_dir = codec_dir / "ros";
  fs::create_directories(codec_ros_dir, ec);

  setenv("TANGWEN_LOG_ROOT", log_root.c_str(), 1);
  setenv("TANGWEN_LOG_SESSION", session.c_str(), 1);
  setenv("ROS_LOG_DIR", codec_ros_dir.string().c_str(), 1);

  fs::path codec_log_file = codec_dir / "codec.log";
  int log_fd = open(codec_log_file.string().c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
  if (log_fd >= 0)
  {
    (void)dup2(log_fd, STDOUT_FILENO);
    (void)dup2(log_fd, STDERR_FILENO);
    if (log_fd > STDERR_FILENO)
    {
      close(log_fd);
    }
  }
}
}  // namespace

ClStereoCodecManager::~ClStereoCodecManager()
{
  stopAll();
}

void ClStereoCodecManager::onInitialize()
{
  auto node = this->getNode();

  left_process_.node_name = node->declare_parameter<std::string>(
    "stereo_codec_left_node_name", "hobot_codec_left");
  left_process_.input_topic = node->declare_parameter<std::string>(
    "stereo_codec_left_in_topic", "/camera/left/image_nv12");
  left_process_.output_topic = node->declare_parameter<std::string>(
    "stereo_codec_left_out_topic", "/camera/left/image_jpeg");

  right_process_.node_name = node->declare_parameter<std::string>(
    "stereo_codec_right_node_name", "hobot_codec_right");
  right_process_.input_topic = node->declare_parameter<std::string>(
    "stereo_codec_right_in_topic", "/camera/right/image_nv12");
  right_process_.output_topic = node->declare_parameter<std::string>(
    "stereo_codec_right_out_topic", "/camera/right/image_jpeg");

  codec_in_mode_ = node->declare_parameter<std::string>("stereo_codec_in_mode", "ros");
  codec_in_format_ = node->declare_parameter<std::string>("stereo_codec_in_format", "nv12");
  codec_out_mode_ = node->declare_parameter<std::string>("stereo_codec_out_mode", "ros");
  codec_out_format_ = node->declare_parameter<std::string>("stereo_codec_out_format", "jpeg");
  codec_log_level_ = node->declare_parameter<std::string>("stereo_codec_log_level", "warn");

  if (codec_in_mode_.empty())
  {
    codec_in_mode_ = "ros";
  }
  if (codec_in_format_.empty())
  {
    codec_in_format_ = "nv12";
  }
  if (codec_out_mode_.empty())
  {
    codec_out_mode_ = "ros";
  }
  if (codec_out_format_.empty())
  {
    codec_out_format_ = "jpeg";
  }
  if (codec_log_level_.empty())
  {
    codec_log_level_ = "warn";
  }
}

bool ClStereoCodecManager::ensureStarted()
{
  std::lock_guard<std::mutex> guard(mutex_);
  return ensureStartedLocked();
}

bool ClStereoCodecManager::isRunning()
{
  std::lock_guard<std::mutex> guard(mutex_);
  refreshProcessState(left_process_);
  refreshProcessState(right_process_);
  return left_process_.pid > 0 && right_process_.pid > 0;
}

void ClStereoCodecManager::stopAll()
{
  std::lock_guard<std::mutex> guard(mutex_);
  stopProcess(left_process_);
  stopProcess(right_process_);
}

bool ClStereoCodecManager::ensureStartedLocked()
{
  refreshProcessState(left_process_);
  refreshProcessState(right_process_);

  if (left_process_.pid > 0 && right_process_.pid > 0)
  {
    return true;
  }

  // Avoid half-started pair.
  stopProcess(left_process_);
  stopProcess(right_process_);

  bool left_ok = launchProcess(left_process_);
  bool right_ok = launchProcess(right_process_);

  if (!left_ok || !right_ok)
  {
    RCLCPP_ERROR(getLogger(), "[ClStereoCodecManager] Failed to launch stereo codec processes");
    stopProcess(left_process_);
    stopProcess(right_process_);
    return false;
  }

  RCLCPP_INFO(
    getLogger(),
    "[ClStereoCodecManager] Started codec pair: left_pid=%d right_pid=%d",
    static_cast<int>(left_process_.pid), static_cast<int>(right_process_.pid));
  return true;
}

bool ClStereoCodecManager::launchProcess(ProcessInfo & proc)
{
  if (proc.pid > 0)
  {
    return true;
  }

  pid_t pid = fork();
  if (pid < 0)
  {
    RCLCPP_ERROR(
      getLogger(), "[ClStereoCodecManager] fork() failed for %s: %s",
      proc.node_name.c_str(), std::strerror(errno));
    return false;
  }

  if (pid == 0)
  {
    // Child process.
    if (setsid() < 0)
    {
      _exit(127);
    }

    configureCodecChildLogging();

    std::vector<std::string> args{
      "ros2",
      "launch",
      "hobot_codec",
      "hobot_codec_encode.launch.py",
      "codec_in_mode:=" + codec_in_mode_,
      "codec_in_format:=" + codec_in_format_,
      "codec_out_mode:=" + codec_out_mode_,
      "codec_out_format:=" + codec_out_format_,
      "codec_sub_topic:=" + proc.input_topic,
      "codec_pub_topic:=" + proc.output_topic,
      "log_level:=" + codec_log_level_
    };
    std::vector<char *> argv;
    argv.reserve(args.size() + 1);
    for (auto & arg : args)
    {
      argv.push_back(const_cast<char *>(arg.c_str()));
    }
    argv.push_back(nullptr);

    execvp("ros2", argv.data());
    _exit(127);
  }

  proc.pid = pid;
  RCLCPP_INFO(
    getLogger(), "[ClStereoCodecManager] Spawned %s pid=%d",
    proc.node_name.c_str(), static_cast<int>(proc.pid));

  std::this_thread::sleep_for(std::chrono::milliseconds(kLaunchHealthCheckMs));
  refreshProcessState(proc);
  if (proc.pid <= 0)
  {
    RCLCPP_ERROR(
      getLogger(),
      "[ClStereoCodecManager] %s exited during startup health check (%d ms)",
      proc.node_name.c_str(), kLaunchHealthCheckMs);
    return false;
  }

  return true;
}

void ClStereoCodecManager::refreshProcessState(ProcessInfo & proc)
{
  if (proc.pid <= 0)
  {
    return;
  }

  int status = 0;
  pid_t ret = waitpid(proc.pid, &status, WNOHANG);
  if (ret == 0)
  {
    return;
  }

  if (ret == proc.pid)
  {
    RCLCPP_WARN(
      getLogger(),
      "[ClStereoCodecManager] Codec process exited: %s pid=%d status=%d",
      proc.node_name.c_str(), static_cast<int>(proc.pid), status);
    proc.pid = -1;
    return;
  }

  if (ret < 0 && errno == ECHILD)
  {
    proc.pid = -1;
  }
}

bool ClStereoCodecManager::stopProcessWithSignal(ProcessInfo & proc, int signal_value, int wait_ms)
{
  if (proc.pid <= 0)
  {
    return true;
  }

  if (kill(-proc.pid, signal_value) != 0 && errno != ESRCH)
  {
    RCLCPP_WARN(
      getLogger(),
      "[ClStereoCodecManager] kill(%d) failed for %s pid=%d: %s",
      signal_value, proc.node_name.c_str(), static_cast<int>(proc.pid), std::strerror(errno));
  }

  int waited = 0;
  while (waited < wait_ms)
  {
    refreshProcessState(proc);
    if (proc.pid <= 0)
    {
      return true;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(kStopPollMs));
    waited += kStopPollMs;
  }

  refreshProcessState(proc);
  return proc.pid <= 0;
}

void ClStereoCodecManager::stopProcess(ProcessInfo & proc)
{
  if (proc.pid <= 0)
  {
    return;
  }

  if (stopProcessWithSignal(proc, SIGINT, kStopSignalWaitMs))
  {
    return;
  }

  if (stopProcessWithSignal(proc, SIGTERM, kStopSignalWaitMs))
  {
    return;
  }

  pid_t pid_snapshot = proc.pid;
  if (pid_snapshot > 0)
  {
    kill(-pid_snapshot, SIGKILL);
    int status = 0;
    waitpid(pid_snapshot, &status, 0);
  }
  proc.pid = -1;

  RCLCPP_WARN(
    getLogger(),
    "[ClStereoCodecManager] Force-killed codec process %s",
    proc.node_name.c_str());
}

}  // namespace sm_tw::cl_vision
