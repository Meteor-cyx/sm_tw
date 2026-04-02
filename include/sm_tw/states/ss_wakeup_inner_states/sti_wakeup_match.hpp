// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include "sm_tw/events/events.hpp"
#include "sm_tw/superstates/ss_wakeup.hpp"

namespace sm_tw
{
class StStandby;
class OrVision;
class CbWakeupStereoPublish;
}

namespace sm_tw
{
namespace SS_WAKEUP
{
namespace inner_states
{

struct StiCloudInference;

// Logic: 唤醒匹配（查VAD，持续录音）
struct StiWakeupMatch : smacc2::SmaccState<StiWakeupMatch, SsWakeup>
{
  using SmaccState::SmaccState;

  typedef boost::mpl::list<
    // 匹配完成，不论结果，前往云端推理（带有补充数据）
    smacc2::Transition<ev2::EvWakeupMatchFinished, StiCloudInference>,
    // Session service 调用失败，回退到 Standby
    smacc2::Transition<ev2::EvSessionStartFailed, sm_tw::StStandby>
  > reactions;

  static void staticConfigure();

  void onEntry();
};

} // namespace inner_states
} // namespace SS_WAKEUP
} // namespace sm_tw
