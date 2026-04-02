// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_initializing/cb_boot_init_flow.hpp"

#include "sm_tw/clients/cl_retrieval/cl_retrieve_service.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/retrieval/smctx_tokens.hpp"
#include "sm_tw/sm_tw.hpp"

#include <chrono>
#include <ctime>
#include <string>
#include <vector>

namespace sm_tw
{

namespace
{

using namespace std::chrono_literals;

constexpr auto kPlaceholderWait = std::chrono::milliseconds(2000);
constexpr auto kPlaceholderPollInterval = std::chrono::milliseconds(50);
constexpr int kBootRetrieveTopK = 10;

}  // namespace

void CbBootInitFlow::onEntry()
{
  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbBootInitFlow] Failed to access SmTw state machine");
    this->postEvent<ev2::EvBootSelfCheckFailed>();
    return;
  }

  this->requiresClient(retrieve_client_);

  RCLCPP_INFO(getLogger(), "[CbBootInitFlow] Placeholder boot self-check started");

  if (!waitPlaceholderWindow(kPlaceholderWait))
  {
    RCLCPP_WARN(getLogger(), "[CbBootInitFlow] Placeholder boot self-check interrupted");
    return;
  }

  sm->last_boot_retrieve_results.clear();

  std::vector<std::string> extra_tokens = {std::string(retrieval::smctx::kStateInitializing)};
  if (sm->is_first_initialization_today)
  {
    extra_tokens.push_back(std::string(retrieval::smctx::kBootDailyFirst));

    const auto date_tokens = retrieval::smctx::buildGregorianDateTokens(std::time(nullptr));
    extra_tokens.insert(extra_tokens.end(), date_tokens.begin(), date_tokens.end());
  }

  RCLCPP_INFO(
    getLogger(),
    "[CbBootInitFlow] Boot retrieve triggered with %zu smctx token(s), first_init_today=%s",
    extra_tokens.size(),
    sm->is_first_initialization_today ? "true" : "false");

  sm->last_boot_retrieve_results = retrieve_client_->retrieve(extra_tokens, kBootRetrieveTopK);

  if (sm->last_boot_retrieve_results.empty())
  {
    RCLCPP_WARN(
      getLogger(),
      "[CbBootInitFlow] Boot retrieve returned no entries or service unavailable");
  }
  else
  {
    RCLCPP_INFO(
      getLogger(),
      "[CbBootInitFlow] Boot retrieve completed with %zu entrie(s), top entry=%s",
      sm->last_boot_retrieve_results.size(),
      sm->last_boot_retrieve_results.front().entry_id.c_str());
  }

  if (sm->is_first_initialization_today)
  {
    if (!sm->persistDailyState())
    {
      RCLCPP_WARN(
        getLogger(),
        "[CbBootInitFlow] Failed to persist daily state file: %s",
        sm->daily_state_path.c_str());
    }
    else
    {
      sm->daily_state_status = DailyStateStatus::ValidToday;
      sm->is_first_initialization_today = false;
    }
  }

  this->postEvent<ev2::EvBootSelfCheckPassed>();
}

void CbBootInitFlow::onExit() {}

bool CbBootInitFlow::waitPlaceholderWindow(std::chrono::milliseconds duration)
{
  const auto start_time = std::chrono::steady_clock::now();

  while (rclcpp::ok() && !this->isShutdownRequested())
  {
    const auto elapsed =
      std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::steady_clock::now() - start_time);
    if (elapsed >= duration)
    {
      return true;
    }

    rclcpp::sleep_for(kPlaceholderPollInterval);
  }

  return false;
}

}  // namespace sm_tw
