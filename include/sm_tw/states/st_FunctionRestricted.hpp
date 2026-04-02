// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{
struct SmTw;

// STATE DECLARATION
struct StFunctionRestricted : smacc2::SmaccState<StFunctionRestricted, SmTw>
{
  using SmaccState::SmaccState;

  // TRANSITION TABLE
  typedef boost::mpl::list<
      // Transition back to normal or maintenance
  > reactions;

  // STATE FUNCTIONS
  static void staticConfigure();

  void runtimeConfigure();

  void onEntry();

  void onExit();
};
}  // namespace sm_tw
