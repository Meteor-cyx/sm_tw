// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_interacting/cb_wait_cloud_playback_finished.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_playback_finished_sub.hpp"
#include "sm_tw/events/events.hpp"

namespace sm_tw
{

void CbWaitCloudPlaybackFinished::onEntry()
{
  triggered_ = false;
  this->requiresClient(subscriber_);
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

void CbWaitCloudPlaybackFinished::onCloudPlaybackFinishedReceived(const std_msgs::msg::Empty &)
{
  if (triggered_)
  {
    return;
  }

  triggered_ = true;
  this->postEvent<ev2::EvCloudPlaybackFinished>();
}

}  // namespace sm_tw
