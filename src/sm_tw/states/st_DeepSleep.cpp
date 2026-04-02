// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_DeepSleep.hpp"

namespace sm_tw
{

void StDeepSleep::staticConfigure() {}

void StDeepSleep::runtimeConfigure() {}

void StDeepSleep::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StDeepSleep] Entering Deep Sleep.");
}

void StDeepSleep::onExit()
{
  RCLCPP_INFO(getLogger(), "[StDeepSleep] Waking from Deep Sleep.");
}

}  // namespace sm_tw
