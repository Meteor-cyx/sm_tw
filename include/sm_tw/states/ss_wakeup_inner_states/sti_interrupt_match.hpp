// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <cl_ros2_timer/client_behaviors/cb_timer_countdown_once.hpp>
#include <smacc2/smacc.hpp>

#include "sm_tw/superstates/ss_wakeup.hpp"

namespace sm_tw
{
class OrTimer;
class StStandby;

namespace SS_WAKEUP
{
namespace inner_states
{

// Logic: 打断冷却策略（本地等待 2 秒后回待机）
struct StiInterruptMatch : smacc2::SmaccState<StiInterruptMatch, SsWakeup>
{
  using SmaccState::SmaccState;

  typedef boost::mpl::list<
    smacc2::Transition<
      cl_ros2_timer::EvTimer<cl_ros2_timer::CbTimerCountdownOnce, sm_tw::OrTimer>,
      sm_tw::StStandby>
  > reactions;

  static void staticConfigure();

  void onEntry();
};

} // namespace inner_states
} // namespace SS_WAKEUP
} // namespace sm_tw
