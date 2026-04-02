// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <cl_ros2_timer/client_behaviors/cb_timer_countdown_once.hpp>

#include "sm_tw/orthogonals/or_timer.hpp"
#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/ss_wakeup_inner_states/sti_interrupt_match.hpp"

namespace sm_tw::SS_WAKEUP::inner_states
{

void StiInterruptMatch::staticConfigure()
{
  configure_orthogonal<sm_tw::OrTimer, cl_ros2_timer::CbTimerCountdownOnce>(2);
}

void StiInterruptMatch::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StiInterruptMatch] Interrupt cooldown for 2s before standby");
}

}  // namespace sm_tw::SS_WAKEUP::inner_states
