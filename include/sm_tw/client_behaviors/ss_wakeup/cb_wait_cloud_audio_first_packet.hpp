// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <std_msgs/msg/u_int8_multi_array.hpp>

#include <boost/signals2/connection.hpp>

namespace sm_tw
{
namespace cl_voice
{
class ClAudioStreamSub;
}

class CbWaitCloudAudioFirstPacket : public smacc2::SmaccClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  void onAudioStreamReceived(const std_msgs::msg::UInt8MultiArray & msg);

  cl_voice::ClAudioStreamSub * subscriber_ = nullptr;
  boost::signals2::connection connection_;
  bool triggered_ = false;
};

}  // namespace sm_tw
