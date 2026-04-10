// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <robot_msg/msg/cloud_turn_playback_control.hpp>
#include <smacc2/client_bases/smacc_publisher_client.hpp>

#include <string>

namespace sm_tw::cl_robot_comm
{

class ClCloudTurnPlaybackControlPub : public smacc2::client_bases::SmaccPublisherClient
{
public:
  explicit ClCloudTurnPlaybackControlPub(
    const std::string & topic = "/cloud_turn_playback_control", int queue_size = 10)
  {
    topicName = topic;
    queueSize = queue_size;
  }

  void onInitialize() override
  {
    if (!topicName)
    {
      topicName = "/cloud_turn_playback_control";
    }
    this->configure<robot_msg::msg::CloudTurnPlaybackControl>(*topicName);
  }

  void publishCommand(const std::string & turn_id, uint8_t command)
  {
    if (turn_id.empty())
    {
      return;
    }

    robot_msg::msg::CloudTurnPlaybackControl msg;
    msg.turn_id = turn_id;
    msg.command = command;
    this->publish(msg);
  }
};

}  // namespace sm_tw::cl_robot_comm
