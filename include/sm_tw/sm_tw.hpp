// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include "sm_tw/clients/cl_retrieval/cl_retrieve_service.hpp"

#include <cstdint>
#include <smacc2/smacc.hpp>
#include <string>
#include <vector>

namespace sm_tw
{

// ============================================
// 唤醒来源枚举 (Entry Reason Enum)
// ============================================
enum class EntryReason { WAKEUP, INTERRUPT, END };
enum class TurnKind { WAKEUP, INTERRUPT, FOLLOWUP };

enum class DailyStateStatus { ValidToday, Stale, Missing, Corrupt, ClockUncertain };

// cloud inference timeout ticks (OrTimer uses 1s period).
extern int64_t cloud_timeout_ticks;
const char * turnKindToString(TurnKind kind);
std::string buildTurnId(TurnKind kind);

}  // namespace sm_tw

namespace sm_tw
{

// Forward declarations
class StInitializing;
class StStandby;
namespace SS_WAKEUP { struct SsWakeup; }
class StInteracting;
class StIdle;
class StDeepSleep;
class StMaintenance;
class StCriticalFailure;
class StFunctionRestricted;
class StEnvironmentBuilding;

struct SmTw : public smacc2::SmaccStateMachineBase<SmTw, StInitializing>
{
  using SmaccStateMachineBase::SmaccStateMachineBase;

  EntryReason entry_reason = EntryReason::WAKEUP;
  std::string active_turn_id;
  TurnKind active_turn_kind = TurnKind::WAKEUP;
  std::string pending_interrupt_reason;
  std::vector<std::string> pending_interrupt_chunks;
  std::vector<std::string> pending_interrupt_window;
  std::string daily_state_path;
  bool is_first_initialization_today = false;
  DailyStateStatus daily_state_status = DailyStateStatus::Missing;
  std::vector<cl_retrieval::RetrievedEntry> last_boot_retrieve_results;

  bool persistDailyState() const;
  virtual void onInitialize() override;
};

}  // namespace sm_tw
