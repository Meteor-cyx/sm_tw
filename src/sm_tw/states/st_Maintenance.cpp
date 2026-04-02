// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_Maintenance.hpp"

namespace sm_tw
{

void StMaintenance::staticConfigure() {}

void StMaintenance::runtimeConfigure() {}

void StMaintenance::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StMaintenance] Performing system maintenance/updates.");
}

void StMaintenance::onExit()
{
  RCLCPP_INFO(getLogger(), "[StMaintenance] Maintenance complete.");
}

}  // namespace sm_tw
