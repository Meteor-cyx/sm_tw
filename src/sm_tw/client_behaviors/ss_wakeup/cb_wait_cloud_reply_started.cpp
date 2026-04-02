// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/ss_wakeup/cb_wait_cloud_reply_started.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_session_reply_started_sub.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

void CbWaitCloudReplyStarted::onEntry()
{
  triggered_ = false;
  this->requiresClient(subscriber_);

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbWaitCloudReplyStarted] Failed to access SmTw state machine");
    return;
  }

  if (!sm->active_session_id.empty() &&
    subscriber_->hasCachedSessionStarted(sm->active_session_id))
  {
    triggered_ = true;
    this->postEvent<ev2::EvCloudSessionReplyStarted>();
    return;
  }

  connection_ = subscriber_->onMessageReceived(
    &CbWaitCloudReplyStarted::onCloudReplyStartedReceived, this);

  if (!triggered_ && !sm->active_session_id.empty() &&
    subscriber_->hasCachedSessionStarted(sm->active_session_id))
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

void CbWaitCloudReplyStarted::onCloudReplyStartedReceived(
  const robot_msg::msg::CloudSessionReplyStarted & msg)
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

  if (sm->active_session_id.empty())
  {
    RCLCPP_WARN(getLogger(), "[CbWaitCloudReplyStarted] Ignoring reply start with no active session");
    return;
  }

  if (msg.session_id != sm->active_session_id)
  {
    RCLCPP_WARN(
      getLogger(),
      "[CbWaitCloudReplyStarted] Ignoring stale reply start: msg=%s active=%s",
      msg.session_id.c_str(), sm->active_session_id.c_str());
    return;
  }

  triggered_ = true;
  this->postEvent<ev2::EvCloudSessionReplyStarted>();
}

}  // namespace sm_tw
