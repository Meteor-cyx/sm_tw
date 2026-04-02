// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_Idle.hpp"

namespace sm_tw
{

void StIdle::staticConfigure() {}

void StIdle::runtimeConfigure() {}

void StIdle::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StIdle] Entering Idle state (Low power mode).");
}

void StIdle::onExit()
{
  RCLCPP_INFO(getLogger(), "[StIdle] Exiting Idle state.");
}

}  // namespace sm_tw
