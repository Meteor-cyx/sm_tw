// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_EnvironmentBuilding.hpp"

namespace sm_tw
{

void StEnvironmentBuilding::staticConfigure() {}

void StEnvironmentBuilding::runtimeConfigure() {}

void StEnvironmentBuilding::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StEnvironmentBuilding] Building environment map...");
}

void StEnvironmentBuilding::onExit()
{
  RCLCPP_INFO(getLogger(), "[StEnvironmentBuilding] Environment building complete.");
}

}  // namespace sm_tw
