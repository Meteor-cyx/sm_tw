// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/client_bases/smacc_subscriber_client.hpp>
#include <std_msgs/msg/u_int8_multi_array.hpp>

namespace sm_tw::cl_voice
{

class ClAudioStreamSub
  : public smacc2::client_bases::SmaccSubscriberClient<std_msgs::msg::UInt8MultiArray>
{
public:
  ClAudioStreamSub()
  : smacc2::client_bases::SmaccSubscriberClient<std_msgs::msg::UInt8MultiArray>("/audio_stream")
  {
  }

  virtual ~ClAudioStreamSub() {}
};

}  // namespace sm_tw::cl_voice
