// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include "sm_tw/events/events.hpp"

namespace sm_tw
{
struct SmTw;
class OrUserManager;
class OrVision;
class CbPassiveWakeWatcher;
class CbStandbyStereoBuffer;
namespace SS_WAKEUP
{
struct SsWakeup;
}

struct StStandby : smacc2::SmaccState<StStandby, SmTw>
{
  using SmaccState::SmaccState;

  typedef boost::mpl::list<
    smacc2::Transition<ev2::EvWakeByKeyword,  sm_tw::SS_WAKEUP::SsWakeup, smacc2::default_transition_tags::SUCCESS>,
    smacc2::Transition<ev2::EvWakeByAVFusion, sm_tw::SS_WAKEUP::SsWakeup, smacc2::default_transition_tags::SUCCESS>,
    smacc2::Transition<ev2::EvWakeByGesture,  sm_tw::SS_WAKEUP::SsWakeup, smacc2::default_transition_tags::SUCCESS>,
    smacc2::Transition<ev2::EvWakeByGaze,     sm_tw::SS_WAKEUP::SsWakeup, smacc2::default_transition_tags::SUCCESS>
  > reactions;

  static void staticConfigure();

  void runtimeConfigure();

  void onEntry();

  void onExit();
};

}  // namespace sm_tw
