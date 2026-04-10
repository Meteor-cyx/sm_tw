// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <robot_msg/msg/cloud_turn_reply_started.hpp>

#include <boost/signals2/connection.hpp>

namespace sm_tw
{
namespace cl_robot_comm
{
class ClCloudTurnReplyStartedSub;
}

class CbWaitCloudReplyStarted : public smacc2::SmaccClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  void onCloudTurnReplyStartedReceived(const robot_msg::msg::CloudTurnReplyStarted & msg);

  cl_robot_comm::ClCloudTurnReplyStartedSub * client_ = nullptr;
  boost::signals2::connection connection_;
  bool triggered_ = false;
};

}  // namespace sm_tw
