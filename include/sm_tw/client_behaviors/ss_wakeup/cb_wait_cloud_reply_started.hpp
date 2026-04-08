// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <robot_msg/action/cloud_turn.hpp>

#include <boost/signals2/connection.hpp>

namespace sm_tw
{
namespace cl_robot_comm
{
class ClCloudTurnActionClient;
}

class CbWaitCloudReplyStarted : public smacc2::SmaccClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  void onCloudTurnFeedbackReceived(const robot_msg::action::CloudTurn::Feedback & msg);

  cl_robot_comm::ClCloudTurnActionClient * client_ = nullptr;
  boost::signals2::connection connection_;
  bool triggered_ = false;
};

}  // namespace sm_tw
