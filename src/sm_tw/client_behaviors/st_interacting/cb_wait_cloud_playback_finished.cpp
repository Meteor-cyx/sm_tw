// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_interacting/cb_wait_cloud_playback_finished.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_playback_finished_sub.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

void CbWaitCloudPlaybackFinished::onEntry()
{
  triggered_ = false;
  this->requiresClient(subscriber_);
  if (subscriber_ == nullptr)
  {
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (
    sm != nullptr && !sm->active_turn_id.empty() &&
    subscriber_->hasCachedTurnFinished(sm->active_turn_id))
  {
    robot_msg::msg::CloudPlaybackFinished cached;
    cached.turn_id = sm->active_turn_id;
    onCloudPlaybackFinishedReceived(cached);
    if (triggered_)
    {
      return;
    }
  }

  connection_ = subscriber_->onMessageReceived(
    &CbWaitCloudPlaybackFinished::onCloudPlaybackFinishedReceived, this);
}

void CbWaitCloudPlaybackFinished::onExit()
{
  if (connection_.connected())
  {
    connection_.disconnect();
  }
}

void CbWaitCloudPlaybackFinished::onCloudPlaybackFinishedReceived(
  const robot_msg::msg::CloudPlaybackFinished & msg)
{
  if (triggered_)
  {
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm == nullptr || sm->active_turn_id.empty())
  {
    return;
  }

  if (msg.turn_id != sm->active_turn_id)
  {
    return;
  }

  triggered_ = true;
  this->postEvent<ev2::EvCloudPlaybackFinished>();
}

}  // namespace sm_tw
