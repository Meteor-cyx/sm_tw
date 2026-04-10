// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <robot_msg/msg/cloud_playback_finished.hpp>

#include <boost/signals2/connection.hpp>

namespace sm_tw
{
namespace cl_robot_comm
{
class ClCloudPlaybackFinishedSub;
}

class CbWaitCloudPlaybackFinished : public smacc2::SmaccClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  void onCloudPlaybackFinishedReceived(const robot_msg::msg::CloudPlaybackFinished & msg);

  cl_robot_comm::ClCloudPlaybackFinishedSub * subscriber_ = nullptr;
  boost::signals2::connection connection_;
  bool triggered_ = false;
};

}  // namespace sm_tw
