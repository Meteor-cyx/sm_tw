// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/ss_wakeup/cb_wait_cloud_audio_first_packet.hpp"
#include "sm_tw/clients/cl_voice/cl_audio_stream_sub.hpp"
#include "sm_tw/events/events.hpp"

namespace sm_tw
{

void CbWaitCloudAudioFirstPacket::onEntry()
{
  triggered_ = false;
  this->requiresClient(subscriber_);
  connection_ = subscriber_->onMessageReceived(
    &CbWaitCloudAudioFirstPacket::onAudioStreamReceived, this);
}

void CbWaitCloudAudioFirstPacket::onExit()
{
  if (connection_.connected())
  {
    connection_.disconnect();
  }
}

void CbWaitCloudAudioFirstPacket::onAudioStreamReceived(
  const std_msgs::msg::UInt8MultiArray & msg)
{
  if (triggered_ || msg.data.empty())
  {
    return;
  }

  triggered_ = true;
  this->postEvent<ev2::EvCloudReplyReceived>();
}

}  // namespace sm_tw
