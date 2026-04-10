// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <ctime>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>

#include "sm_tw/orthogonals/or_retrieval.hpp"
#include "sm_tw/orthogonals/or_robot_comm.hpp"
#include "sm_tw/orthogonals/or_timer.hpp"
#include "sm_tw/orthogonals/or_user_manager.hpp"
#include "sm_tw/orthogonals/or_vision.hpp"
#include "sm_tw/orthogonals/or_voice.hpp"
#include "sm_tw/runtime_paths.hpp"
#include "sm_tw/sm_tw_full.hpp"

namespace sm_tw
{

namespace
{

constexpr char kDailyStateFilename[] = ".sm_tw_daily_init_state.txt";
constexpr std::time_t kClockSkewToleranceSeconds = 300;
std::atomic<uint64_t> g_turn_sequence{0};

std::string trimLine(std::string line)
{
  while (!line.empty() && (line.back() == '\n' || line.back() == '\r'))
  {
    line.pop_back();
  }
  return line;
}

std::tm toLocalTime(std::time_t timestamp)
{
  std::tm local_time{};
#if defined(_WIN32)
  localtime_s(&local_time, &timestamp);
#else
  localtime_r(&timestamp, &local_time);
#endif
  return local_time;
}

std::string formatLocalDate(std::time_t timestamp)
{
  const auto local_time = toLocalTime(timestamp);
  std::ostringstream stream;
  stream << std::put_time(&local_time, "%Y-%m-%d");
  return stream.str();
}

std::string formatLocalTimestamp(std::time_t timestamp)
{
  const auto local_time = toLocalTime(timestamp);
  std::ostringstream stream;
  stream << std::put_time(&local_time, "%Y-%m-%d-%H-%M-%S");
  return stream.str();
}

std::optional<std::time_t> parseUnixTimestamp(const std::string & line)
{
  if (line.empty())
  {
    return std::nullopt;
  }

  try
  {
    std::size_t processed = 0;
    const auto parsed = std::stoll(line, &processed, 10);
    if (processed != line.size() || parsed < 0)
    {
      return std::nullopt;
    }
    return static_cast<std::time_t>(parsed);
  }
  catch (const std::exception &)
  {
    return std::nullopt;
  }
}

std::optional<std::string> parseHumanReadableDate(const std::string & line)
{
  if (line.size() < 19)
  {
    return std::nullopt;
  }

  if (line[4] != '-' || line[7] != '-' || line[10] != '-' || line[13] != '-' || line[16] != '-')
  {
    return std::nullopt;
  }

  return line.substr(0, 10);
}

DailyStateStatus evaluateDailyStateFile(const std::filesystem::path & path, std::time_t now)
{
  namespace fs = std::filesystem;
  std::error_code ec;
  if (!fs::exists(path, ec))
  {
    return DailyStateStatus::Missing;
  }

  std::ifstream input(path);
  if (!input.is_open())
  {
    return DailyStateStatus::Corrupt;
  }

  std::string first_line;
  std::string second_line;
  if (!std::getline(input, first_line))
  {
    return DailyStateStatus::Corrupt;
  }
  std::getline(input, second_line);

  first_line = trimLine(std::move(first_line));
  second_line = trimLine(std::move(second_line));

  if (auto stored_epoch = parseUnixTimestamp(second_line))
  {
    if (*stored_epoch > now + kClockSkewToleranceSeconds)
    {
      return DailyStateStatus::ClockUncertain;
    }
    return formatLocalDate(*stored_epoch) == formatLocalDate(now) ?
           DailyStateStatus::ValidToday :
           DailyStateStatus::Stale;
  }

  if (auto stored_date = parseHumanReadableDate(first_line))
  {
    const auto current_date = formatLocalDate(now);
    if (*stored_date > current_date)
    {
      return DailyStateStatus::ClockUncertain;
    }
    return *stored_date == current_date ? DailyStateStatus::ValidToday : DailyStateStatus::Stale;
  }

  return DailyStateStatus::Corrupt;
}

bool isFirstInitializationToday(DailyStateStatus status)
{
  switch (status)
  {
    case DailyStateStatus::Stale:
    case DailyStateStatus::Missing:
    case DailyStateStatus::Corrupt:
      return true;
    case DailyStateStatus::ValidToday:
    case DailyStateStatus::ClockUncertain:
      return false;
  }

  return false;
}

const char * dailyStateStatusToString(DailyStateStatus status)
{
  switch (status)
  {
    case DailyStateStatus::ValidToday:
      return "valid_today";
    case DailyStateStatus::Stale:
      return "stale";
    case DailyStateStatus::Missing:
      return "missing";
    case DailyStateStatus::Corrupt:
      return "corrupt";
    case DailyStateStatus::ClockUncertain:
      return "clock_uncertain";
  }

  return "unknown";
}

const char * turnKindLabel(TurnKind kind)
{
  switch (kind)
  {
    case TurnKind::WAKEUP:
      return "wakeup";
    case TurnKind::INTERRUPT:
      return "interrupt";
    case TurnKind::FOLLOWUP:
      return "followup";
  }

  return "unknown";
}

}  // namespace

int64_t cloud_timeout_ticks = 3;

const char * turnKindToString(TurnKind kind)
{
  return turnKindLabel(kind);
}

std::string buildTurnId(TurnKind kind)
{
  const auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
    std::chrono::system_clock::now().time_since_epoch()).count();
  const auto seq = ++g_turn_sequence;
  return "turn-" + std::string(turnKindLabel(kind)) + "-" + std::to_string(now_ms) + "-" +
         std::to_string(seq);
}

void SmTw::onInitialize()
{
  auto node = this->getNode();
  auto timeout_seconds = node->declare_parameter<double>("cloud_timeout_seconds", 3.0);
  cloud_timeout_ticks = std::max<int64_t>(1, static_cast<int64_t>(std::ceil(timeout_seconds)));

  daily_state_path = (findRepoRoot() / kDailyStateFilename).string();
  last_boot_retrieve_results.clear();

  const auto now = std::time(nullptr);
  daily_state_status = evaluateDailyStateFile(daily_state_path, now);
  is_first_initialization_today = isFirstInitializationToday(daily_state_status);

  RCLCPP_INFO(
    node->get_logger(),
    "[SmTw] daily state path=%s status=%s is_first_initialization_today=%s",
    daily_state_path.c_str(),
    dailyStateStatusToString(daily_state_status),
    is_first_initialization_today ? "true" : "false");

  if (daily_state_status == DailyStateStatus::ClockUncertain)
  {
    RCLCPP_WARN(
      node->get_logger(),
      "[SmTw] clock appears earlier than the stored daily state; boot retrieve will continue without first-init tokens");
  }

  this->createOrthogonal<OrTimer>();
  this->createOrthogonal<OrVision>();
  this->createOrthogonal<OrVoice>();
  this->createOrthogonal<OrRobotComm>();
  this->createOrthogonal<OrUserManager>();
  this->createOrthogonal<OrRetrieval>();
}

bool SmTw::persistDailyState() const
{
  namespace fs = std::filesystem;

  if (daily_state_path.empty())
  {
    return false;
  }

  std::error_code ec;
  const fs::path target_path(daily_state_path);
  if (!target_path.has_parent_path())
  {
    return false;
  }

  fs::create_directories(target_path.parent_path(), ec);
  if (ec)
  {
    return false;
  }

  const auto now = std::time(nullptr);
  const std::string human_readable_timestamp = formatLocalTimestamp(now);
  const std::string unix_timestamp = std::to_string(static_cast<long long>(now));

  fs::path temp_path = target_path;
  temp_path += ".tmp";

  {
    std::ofstream output(temp_path, std::ios::trunc);
    if (!output.is_open())
    {
      return false;
    }

    output << human_readable_timestamp << '\n';
    output << unix_timestamp << '\n';

    if (!output.good())
    {
      output.close();
      std::error_code remove_ec;
      fs::remove(temp_path, remove_ec);
      return false;
    }
  }

  fs::rename(temp_path, target_path, ec);
  if (ec)
  {
    std::error_code remove_ec;
    fs::remove(temp_path, remove_ec);
    return false;
  }

  return true;
}

}  // namespace sm_tw
