// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{
struct SmTw;

namespace SS_WAKEUP
{
namespace inner_states
{
// Forward declarations for this superstate's children
struct StiEntryRouter;
struct StiWakeupMatch;
struct StiInterruptMatch;
struct StiEndMatch;
struct StiCloudInference;
} // namespace inner_states

// State: Wakeup (Container Superstate)
// Defines the initial state as StiEntryRouter.
using namespace inner_states;

struct SsWakeup : smacc2::SmaccState<SsWakeup, SmTw, StiEntryRouter>
{
  using SmaccState::SmaccState;

  typedef boost::mpl::list<
      // Global transitions for this superstate
  > reactions;

  static void staticConfigure();

  void runtimeConfigure();

  void onEntry();

  void onExit();
};

} // namespace SS_WAKEUP
}  // namespace sm_tw
