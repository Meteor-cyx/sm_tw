// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/superstates/ss_wakeup.hpp"

namespace sm_tw::SS_WAKEUP
{

void SsWakeup::staticConfigure() {}

void SsWakeup::runtimeConfigure() {}

void SsWakeup::onEntry()
{
  RCLCPP_INFO(getLogger(), "[SsWakeup] 唤醒开始");
}

void SsWakeup::onExit()
{
  RCLCPP_INFO(getLogger(), "[SsWakeup] 唤醒结束");
}

}  // namespace sm_tw::SS_WAKEUP
