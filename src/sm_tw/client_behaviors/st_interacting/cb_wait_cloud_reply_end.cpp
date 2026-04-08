// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_interacting/cb_wait_cloud_reply_end.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_action_client.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

void CbWaitCloudReplyEnd::onEntry()
{
  triggered_ = false;
  this->requiresClient(client_);
  if (client_ == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbWaitCloudReplyEnd] Missing CloudTurn action client");
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm != nullptr && !sm->active_turn_id.empty())
  {
    std::string terminal_state;
    if (client_->getTerminalState(sm->active_turn_id, terminal_state))
    {
      robot_msg::action::CloudTurn::Result cached;
      cached.turn_id = sm->active_turn_id;
      cached.terminal_state = terminal_state;
      onCloudTurnResultReceived(cached);
      if (triggered_)
      {
        return;
      }
    }
  }

  connection_ = client_->onResultReceived(
    &CbWaitCloudReplyEnd::onCloudTurnResultReceived, this);
}

void CbWaitCloudReplyEnd::onExit()
{
  if (connection_.connected())
  {
    connection_.disconnect();
  }
}

void CbWaitCloudReplyEnd::onCloudTurnResultReceived(
  const robot_msg::action::CloudTurn::Result & msg)
{
  if (triggered_)
  {
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbWaitCloudReplyEnd] Failed to access SmTw state machine");
    return;
  }

  if (sm->active_turn_id.empty())
  {
    RCLCPP_WARN(getLogger(), "[CbWaitCloudReplyEnd] Ignoring turn result with no active turn");
    return;
  }

  if (msg.turn_id != sm->active_turn_id)
  {
    RCLCPP_WARN(
      getLogger(),
      "[CbWaitCloudReplyEnd] Ignoring stale turn result: msg=%s active=%s",
      msg.turn_id.c_str(), sm->active_turn_id.c_str());
    return;
  }

  if (msg.terminal_state != "completed" && msg.terminal_state != "failed")
  {
    return;
  }

  sm->entry_reason = EntryReason::END;
  triggered_ = true;
  this->postEvent<ev2::EvCloudSessionFinished>();
}

}  // namespace sm_tw
