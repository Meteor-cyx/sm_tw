// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/ss_wakeup/cb_wait_cloud_reply_started.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_action_client.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

void CbWaitCloudReplyStarted::onEntry()
{
  triggered_ = false;
  this->requiresClient(client_);
  if (client_ == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbWaitCloudReplyStarted] Missing CloudTurn action client");
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbWaitCloudReplyStarted] Failed to access SmTw state machine");
    return;
  }

  if (!sm->active_turn_id.empty() && client_->hasReplyStarted(sm->active_turn_id))
  {
    triggered_ = true;
    this->postEvent<ev2::EvCloudSessionReplyStarted>();
    return;
  }

  connection_ = client_->onFeedbackReceived(
    &CbWaitCloudReplyStarted::onCloudTurnFeedbackReceived, this);

  if (!triggered_ && !sm->active_turn_id.empty() && client_->hasReplyStarted(sm->active_turn_id))
  {
    triggered_ = true;
    if (connection_.connected())
    {
      connection_.disconnect();
    }
    this->postEvent<ev2::EvCloudSessionReplyStarted>();
  }
}

void CbWaitCloudReplyStarted::onExit()
{
  if (connection_.connected())
  {
    connection_.disconnect();
  }
}

void CbWaitCloudReplyStarted::onCloudTurnFeedbackReceived(
  const robot_msg::action::CloudTurn::Feedback & msg)
{
  if (triggered_)
  {
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbWaitCloudReplyStarted] Failed to access SmTw state machine");
    return;
  }

  if (sm->active_turn_id.empty())
  {
    RCLCPP_WARN(getLogger(), "[CbWaitCloudReplyStarted] Ignoring reply start with no active turn");
    return;
  }

  const bool reply_started =
    msg.state == "reply_started" ||
    (msg.state == "streaming_reply" && msg.received_cloud_audio_chunks > 0);

  if (!reply_started)
  {
    return;
  }

  if (msg.turn_id != sm->active_turn_id)
  {
    RCLCPP_WARN(
      getLogger(),
      "[CbWaitCloudReplyStarted] Ignoring stale reply start: msg=%s active=%s",
      msg.turn_id.c_str(), sm->active_turn_id.c_str());
    return;
  }

  triggered_ = true;
  this->postEvent<ev2::EvCloudSessionReplyStarted>();
}

}  // namespace sm_tw
