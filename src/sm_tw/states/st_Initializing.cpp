// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_initializing/cb_boot_init_flow.hpp"
#include "sm_tw/orthogonals/or_retrieval.hpp"
#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_Initializing.hpp"

namespace sm_tw
{

void StInitializing::staticConfigure()
{
  configure_orthogonal<OrRetrieval, CbBootInitFlow>();
}

void StInitializing::runtimeConfigure() {}

void StInitializing::onEntry()
{
  auto & sm = this->context<SmTw>();
  RCLCPP_INFO(
    getLogger(),
    "[StInitializing] System initializing. daily_state_status=%d is_first_initialization_today=%s",
    static_cast<int>(sm.daily_state_status),
    sm.is_first_initialization_today ? "true" : "false");
}

void StInitializing::onExit()
{
  RCLCPP_INFO(getLogger(), "[StInitializing] Initialization complete.");
}

}  // namespace sm_tw
