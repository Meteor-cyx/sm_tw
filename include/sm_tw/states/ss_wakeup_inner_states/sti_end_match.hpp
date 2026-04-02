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
}

namespace sm_tw
{
namespace SS_WAKEUP
{
namespace inner_states
{

struct StiCloudInference;

// Logic: 结束匹配策略 (等待5秒看是否还有交互意图)
struct StiEndMatch : smacc2::SmaccState<StiEndMatch, SsWakeup>
{
  using SmaccState::SmaccState;

  struct EvIntentDetected : sc::event<EvIntentDetected> {};

  // 结束事件两条出路：新意图或 5 秒超时
  typedef boost::mpl::list<
    smacc2::Transition<EvIntentDetected, StiCloudInference>,  // 5秒内发现新意图 -> 继续去云端对话
    smacc2::Transition<
      cl_ros2_timer::EvTimer<cl_ros2_timer::CbTimerCountdownOnce, sm_tw::OrTimer>,
      sm_tw::StStandby>                                       // 5秒无意图 -> 直接退出交互，回到待机
  > reactions;

  static void staticConfigure();

  void onEntry();
};

} // namespace inner_states
} // namespace SS_WAKEUP
} // namespace sm_tw
