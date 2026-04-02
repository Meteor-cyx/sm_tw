// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace sm_tw::retrieval::smctx
{

inline constexpr char kBootDailyFirst[] = "smctx_boot_daily_first";
inline constexpr char kStateInitializing[] = "smctx_st_initializing";

inline std::string buildYearToken(int year)
{
  return "smctx_date_y_" + std::to_string(year);
}

inline std::string buildMonthToken(int month)
{
  std::ostringstream stream;
  stream << "smctx_date_m_" << std::setw(2) << std::setfill('0') << month;
  return stream.str();
}

inline std::string buildDayToken(int day)
{
  std::ostringstream stream;
  stream << "smctx_date_d_" << std::setw(2) << std::setfill('0') << day;
  return stream.str();
}

inline std::vector<std::string> buildGregorianDateTokens(std::time_t timestamp)
{
  std::tm local_time{};
#if defined(_WIN32)
  localtime_s(&local_time, &timestamp);
#else
  localtime_r(&timestamp, &local_time);
#endif

  return {
    buildYearToken(local_time.tm_year + 1900),
    buildMonthToken(local_time.tm_mon + 1),
    buildDayToken(local_time.tm_mday)};
}

}  // namespace sm_tw::retrieval::smctx
