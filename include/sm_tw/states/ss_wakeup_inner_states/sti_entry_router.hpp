// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include "sm_tw/superstates/ss_wakeup.hpp"

namespace sm_tw
{
namespace SS_WAKEUP
{
namespace inner_states
{

// Forward declarations
struct StiWakeupMatch;
struct StiInterruptMatch;
struct StiEndMatch;

// Logic: 超薄路由器：检查全局黑板的 EntryReason 并分发
struct StiEntryRouter : smacc2::SmaccState<StiEntryRouter, SsWakeup>
{
  using SmaccState::SmaccState;

  // 内部路由事件
  struct EvGoToWakeupMatch : sc::event<EvGoToWakeupMatch> {};
  struct EvGoToInterruptMatch : sc::event<EvGoToInterruptMatch> {};
  struct EvGoToEndMatch : sc::event<EvGoToEndMatch> {};

  typedef boost::mpl::list<
    smacc2::Transition<EvGoToWakeupMatch, StiWakeupMatch>,
    smacc2::Transition<EvGoToInterruptMatch, StiInterruptMatch>,
    smacc2::Transition<EvGoToEndMatch, StiEndMatch>
  > reactions;

  void onEntry();
};

} // namespace inner_states
} // namespace SS_WAKEUP
} // namespace sm_tw
