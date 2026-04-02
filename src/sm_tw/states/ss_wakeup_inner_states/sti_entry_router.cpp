// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/ss_wakeup_inner_states/sti_entry_router.hpp"

namespace sm_tw::SS_WAKEUP::inner_states
{

void StiEntryRouter::onEntry()
{
  auto & sm = this->context<SmTw>();
  EntryReason reason = sm.entry_reason;
  // Consume entry_reason once so END/INTERRUPT do not leak into later wakeups.
  sm.entry_reason = EntryReason::WAKEUP;

  RCLCPP_INFO(getLogger(), "[StiEntryRouter] Routing based on EntryReason: %d", static_cast<int>(reason));

  if (reason == EntryReason::WAKEUP)
  {
    this->postEvent<EvGoToWakeupMatch>();
  }
  else if (reason == EntryReason::INTERRUPT)
  {
    this->postEvent<EvGoToInterruptMatch>();
  }
  else if (reason == EntryReason::END)
  {
    this->postEvent<EvGoToEndMatch>();
  }
}

}  // namespace sm_tw::SS_WAKEUP::inner_states
