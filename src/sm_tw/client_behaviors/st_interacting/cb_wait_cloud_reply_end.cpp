// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_interacting/cb_wait_cloud_reply_end.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_reply_end_sub.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

void CbWaitCloudReplyEnd::onEntry()
{
  triggered_ = false;
  this->requiresClient(subscriber_);
  connection_ = subscriber_->onMessageReceived(
    &CbWaitCloudReplyEnd::onCloudReplyEndReceived, this);
}

void CbWaitCloudReplyEnd::onExit()
{
  if (connection_.connected())
  {
    connection_.disconnect();
  }
}

void CbWaitCloudReplyEnd::onCloudReplyEndReceived(
  const robot_msg::msg::CloudSessionReplyEnd & msg)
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

  if (sm->active_session_id.empty())
  {
    RCLCPP_WARN(getLogger(), "[CbWaitCloudReplyEnd] Ignoring session end with no active session");
    return;
  }

  if (msg.session_id != sm->active_session_id)
  {
    RCLCPP_WARN(
      getLogger(),
      "[CbWaitCloudReplyEnd] Ignoring stale session end: msg=%s active=%s",
      msg.session_id.c_str(), sm->active_session_id.c_str());
    return;
  }

  sm->entry_reason = EntryReason::END;
  triggered_ = true;
  this->postEvent<ev2::EvCloudSessionFinished>();
}

}  // namespace sm_tw
