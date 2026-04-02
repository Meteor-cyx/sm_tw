// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <sr_all_events_go/sr_all_events_go.hpp>
#include "sm_tw/events/events.hpp"

namespace sm_tw
{
struct SmTw;
class OrRobotComm;
class OrUserManager;
class CbInteractionInterruptWatcher;
class CbWaitCloudReplyEnd;
class CbWaitCloudPlaybackFinished;

namespace SS_WAKEUP
{
struct SsWakeup;
}  // namespace SS_WAKEUP

struct StInteracting : smacc2::SmaccState<StInteracting, SmTw>
{
  using SmaccState::SmaccState;

  typedef boost::mpl::list<
    smacc2::Transition<ev2::EvInteractionInterruptRequested, sm_tw::SS_WAKEUP::SsWakeup>,
    smacc2::Transition<ev2::EvInteractionFinished, sm_tw::SS_WAKEUP::SsWakeup>
  > reactions;

  static void staticConfigure();

  void runtimeConfigure();

  void onEntry();

  void onExit();
};

}  // namespace sm_tw
