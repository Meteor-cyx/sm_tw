// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_CriticalFailure.hpp"

namespace sm_tw
{

void StCriticalFailure::staticConfigure() {}

void StCriticalFailure::runtimeConfigure() {}

void StCriticalFailure::onEntry()
{
  RCLCPP_ERROR(getLogger(), "[StCriticalFailure] CRITICAL FAILURE DETECTED! System halted.");
}

void StCriticalFailure::onExit() {}

}  // namespace sm_tw
