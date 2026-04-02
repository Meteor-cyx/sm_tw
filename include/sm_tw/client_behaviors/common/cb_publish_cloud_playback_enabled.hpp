// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{
namespace cl_robot_comm
{
class ClCloudPlaybackEnabledPub;
}

class CbPublishCloudPlaybackEnabled : public smacc2::SmaccClientBehavior
{
public:
  explicit CbPublishCloudPlaybackEnabled(bool enabled);

  void onEntry() override;

private:
  bool enabled_;
  cl_robot_comm::ClCloudPlaybackEnabledPub * publisher_ = nullptr;
};

}  // namespace sm_tw
