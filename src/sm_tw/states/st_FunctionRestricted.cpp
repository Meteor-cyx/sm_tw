// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_FunctionRestricted.hpp"

namespace sm_tw
{

void StFunctionRestricted::staticConfigure() {}

void StFunctionRestricted::runtimeConfigure() {}

void StFunctionRestricted::onEntry()
{
  RCLCPP_WARN(getLogger(), "[StFunctionRestricted] Running in Function Restricted mode.");
}

void StFunctionRestricted::onExit() {}

}  // namespace sm_tw
