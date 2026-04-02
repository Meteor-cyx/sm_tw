// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/client_bases/smacc_subscriber_client.hpp>
#include <std_msgs/msg/empty.hpp>

namespace sm_tw::cl_robot_comm
{

class ClCloudPlaybackFinishedSub :
  public smacc2::client_bases::SmaccSubscriberClient<std_msgs::msg::Empty>
{
public:
  ClCloudPlaybackFinishedSub()
  : smacc2::client_bases::SmaccSubscriberClient<std_msgs::msg::Empty>(
      "/cloud_playback_finished")
  {
  }

  virtual ~ClCloudPlaybackFinishedSub() {}
};

}  // namespace sm_tw::cl_robot_comm
