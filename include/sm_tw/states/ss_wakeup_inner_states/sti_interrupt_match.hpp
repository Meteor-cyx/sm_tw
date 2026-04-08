// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

#include "sm_tw/events/events.hpp"
#include "sm_tw/superstates/ss_wakeup.hpp"

namespace sm_tw
{
class StStandby;
class OrRobotComm;
class OrUserManager;
class OrVision;
class CbInterruptCollectMatch;
class CbWakeupStereoPublish;
class CbPublishCloudPlaybackEnabled;

namespace SS_WAKEUP
{
namespace inner_states
{

struct StiCloudInference;

// Logic: 打断语句采集使用独立行为，只以上一状态识别出的 interrupt delta 为输入起点。
struct StiInterruptMatch : smacc2::SmaccState<StiInterruptMatch, SsWakeup>
{
  using SmaccState::SmaccState;

  typedef boost::mpl::list<
    smacc2::Transition<ev2::EvInterruptMatchFinished, StiCloudInference>,
    smacc2::Transition<ev2::EvSessionStartFailed, sm_tw::StStandby>
  > reactions;

  static void staticConfigure();

  void onEntry();
};

} // namespace inner_states
} // namespace SS_WAKEUP
} // namespace sm_tw
