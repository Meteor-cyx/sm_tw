// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

#include "sm_tw/events/events.hpp"

namespace sm_tw
{
struct SmTw;
class StCriticalFailure;
class StStandby;

// STATE DECLARATION
struct StInitializing : smacc2::SmaccState<StInitializing, SmTw>
{
  using SmaccState::SmaccState;

  // TRANSITION TABLE
  typedef boost::mpl::list<
      smacc2::Transition<ev2::EvBootSelfCheckPassed, StStandby, smacc2::default_transition_tags::SUCCESS>,
      smacc2::Transition<ev2::EvBootSelfCheckFailed, StCriticalFailure, smacc2::default_transition_tags::ABORT>
  > reactions;

  // STATE FUNCTIONS
  static void staticConfigure();

  void runtimeConfigure();

  void onEntry();

  void onExit();
};
}  // namespace sm_tw
