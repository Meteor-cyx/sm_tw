// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/run_sm_tw.hpp"
#include "sm_tw/runtime_paths.hpp"
#include "sm_tw/sm_tw_full.hpp"

#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>

namespace sm_tw
{

namespace
{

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

void configureRuntimeLogEnv()
{
  namespace fs = std::filesystem;
  std::error_code ec;

  std::string log_root = getEnvOrEmpty("TANGWEN_LOG_ROOT");
  if (log_root.empty())
  {
    log_root = (findRepoRoot() / "runtime_logs").string();
  }

  std::string session = getEnvOrEmpty("TANGWEN_LOG_SESSION");
  if (session.empty())
  {
    session = makeSessionTimestamp();
  }

  fs::path ros_log_dir = fs::path(log_root) / session / "sm_tw" / "ros";
  fs::create_directories(ros_log_dir, ec);
  if (ec)
  {
    std::cerr << "[sm_tw] failed to create log directory: " << ros_log_dir
              << " (" << ec.message() << ")" << std::endl;
  }

  setenv("TANGWEN_LOG_ROOT", log_root.c_str(), 1);
  setenv("TANGWEN_LOG_SESSION", session.c_str(), 1);
  setenv("ROS_LOG_DIR", ros_log_dir.string().c_str(), 1);
}

}  // namespace

int runSmTw(int argc, char ** argv)
{
  configureRuntimeLogEnv();
  rclcpp::init(argc, argv);
  smacc2::run<SmTw>();
  return 0;
}

}  // namespace sm_tw
