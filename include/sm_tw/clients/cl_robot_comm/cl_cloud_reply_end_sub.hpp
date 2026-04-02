// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/client_bases/smacc_subscriber_client.hpp>
#include <robot_msg/msg/cloud_session_reply_end.hpp>

namespace sm_tw::cl_robot_comm
{

class ClCloudReplyEndSub :
  public smacc2::client_bases::SmaccSubscriberClient<robot_msg::msg::CloudSessionReplyEnd>
{
public:
  ClCloudReplyEndSub()
  : smacc2::client_bases::SmaccSubscriberClient<robot_msg::msg::CloudSessionReplyEnd>(
      "/cloud_session_reply_end")
  {
  }

  virtual ~ClCloudReplyEndSub() {}
};

}  // namespace sm_tw::cl_robot_comm
