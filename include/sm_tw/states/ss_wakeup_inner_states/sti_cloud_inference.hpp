// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <cl_ros2_timer/client_behaviors/cb_timer_countdown_once.hpp>
#include <smacc2/smacc.hpp>
#include "sm_tw/events/events.hpp"
#include "sm_tw/superstates/ss_wakeup.hpp"

namespace sm_tw
{
class OrTimer;
class OrRobotComm;
class StInteracting;
class StStandby;
class CbWaitCloudReplyStarted;
}

namespace sm_tw
{
namespace SS_WAKEUP
{
namespace inner_states
{

// Logic: Wait cloud reply start after wakeup input is flushed
struct StiCloudInference : smacc2::SmaccState<StiCloudInference, SsWakeup>
{
  using SmaccState::SmaccState;

  typedef boost::mpl::list<
    smacc2::Transition<ev2::EvCloudSessionReplyStarted, sm_tw::StInteracting>,
    smacc2::Transition<cl_ros2_timer::EvTimer<cl_ros2_timer::CbTimerCountdownOnce, OrTimer>, sm_tw::StStandby>
  > reactions;

  static void staticConfigure();

  void onEntry();
};

} // namespace inner_states
} // namespace SS_WAKEUP
} // namespace sm_tw
