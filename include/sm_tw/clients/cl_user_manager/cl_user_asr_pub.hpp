// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/client_bases/smacc_publisher_client.hpp>
#include <robot_msg/msg/asr_text.hpp>

#include <string>

namespace sm_tw::cl_user_manager
{

class ClUserAsrPublisher : public smacc2::client_bases::SmaccPublisherClient
{
public:
  explicit ClUserAsrPublisher(const std::string& topic = "user/asr_stream", int queue_size = 10)
  {
    topicName = topic;
    queueSize = queue_size;
  }

  void onInitialize() override
  {
    if (!topicName)
    {
      topicName = "user/asr_stream";
    }
    this->configure<robot_msg::msg::AsrText>(*topicName);
  }

  void publishText(const std::string& session_id, const std::string& text)
  {
    robot_msg::msg::AsrText msg;
    msg.session_id = session_id;
    msg.text = text;
    this->publish(msg);
  }
};

}  // namespace sm_tw::cl_user_manager
