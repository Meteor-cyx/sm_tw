// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_interacting/cb_wait_cloud_reply_end.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_reply_end_sub.hpp"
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
    RCLCPP_ERROR(getLogger(), "[CbWaitCloudReplyEnd] Missing CloudTurnReplyEnd subscriber");
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm != nullptr && !sm->active_turn_id.empty() && client_->hasCachedTurnEnded(sm->active_turn_id))
  {
    robot_msg::msg::CloudTurnReplyEnd cached;
    cached.turn_id = sm->active_turn_id;
    onCloudTurnReplyEndReceived(cached);
    if (triggered_)
    {
      return;
    }
  }

  connection_ = client_->onMessageReceived(
    &CbWaitCloudReplyEnd::onCloudTurnReplyEndReceived, this);
}

void CbWaitCloudReplyEnd::onExit()
{
  if (connection_.connected())
  {
    connection_.disconnect();
  }
}

void CbWaitCloudReplyEnd::onCloudTurnReplyEndReceived(
  const robot_msg::msg::CloudTurnReplyEnd & msg)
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
    RCLCPP_WARN(getLogger(), "[CbWaitCloudReplyEnd] Ignoring turn reply end with no active turn");
    return;
  }

  if (msg.turn_id != sm->active_turn_id)
  {
    RCLCPP_WARN(
      getLogger(),
      "[CbWaitCloudReplyEnd] Ignoring stale turn reply end: msg=%s active=%s",
      msg.turn_id.c_str(), sm->active_turn_id.c_str());
    return;
  }

  sm->entry_reason = EntryReason::END;
  triggered_ = true;
  this->postEvent<ev2::EvCloudSessionFinished>();
}

}  // namespace sm_tw
