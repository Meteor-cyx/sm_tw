// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/client_bases/smacc_publisher_client.hpp>
#include <std_msgs/msg/string.hpp>

#include <string>

namespace sm_tw::cl_robot_comm
{

class ClStopPlaybackPub : public smacc2::client_bases::SmaccPublisherClient
{
public:
  explicit ClStopPlaybackPub(
    const std::string & topic = "/stop_audio_playback", int queue_size = 10)
  {
    topicName = topic;
    queueSize = queue_size;
  }

  void onInitialize() override
  {
    if (!topicName)
    {
      topicName = "/stop_audio_playback";
    }
    this->configure<std_msgs::msg::String>(*topicName);
  }

  void requestStop(const std::string & reason)
  {
    std_msgs::msg::String msg;
    msg.data = reason;
    this->publish(msg);
  }
};

}  // namespace sm_tw::cl_robot_comm
