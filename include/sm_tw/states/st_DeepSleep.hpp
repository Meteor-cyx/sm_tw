// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{
struct SmTw;

// STATE DECLARATION
struct StDeepSleep : smacc2::SmaccState<StDeepSleep, SmTw>
{
  using SmaccState::SmaccState;

  // TRANSITION TABLE
  typedef boost::mpl::list<
      // Example: Wakeup from deep sleep
      // Transition<EvWakeupTrigger, StInitializing>
  > reactions;

  // STATE FUNCTIONS
  static void staticConfigure();

  void runtimeConfigure();

  void onEntry();

  void onExit();
};
}  // namespace sm_tw
