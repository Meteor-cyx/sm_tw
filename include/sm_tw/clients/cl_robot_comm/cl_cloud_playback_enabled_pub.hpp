// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/client_bases/smacc_publisher_client.hpp>
#include <std_msgs/msg/bool.hpp>

namespace sm_tw::cl_robot_comm
{

class ClCloudPlaybackEnabledPub : public smacc2::client_bases::SmaccPublisherClient
{
public:
  explicit ClCloudPlaybackEnabledPub(
    const std::string & topic = "/cloud_playback_enabled", int queue_size = 10)
  {
    topicName = topic;
    queueSize = queue_size;
  }

  void onInitialize() override
  {
    if (!topicName)
    {
      topicName = "/cloud_playback_enabled";
    }
    this->configure<std_msgs::msg::Bool>(*topicName);
  }

  void publishEnabled(bool enabled)
  {
    std_msgs::msg::Bool msg;
    msg.data = enabled;
    this->publish(msg);
  }
};

}  // namespace sm_tw::cl_robot_comm
