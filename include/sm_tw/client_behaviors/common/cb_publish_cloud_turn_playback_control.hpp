// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{
namespace cl_robot_comm
{
class ClCloudTurnPlaybackControlPub;
}

class CbPublishCloudTurnPlaybackControl : public smacc2::SmaccClientBehavior
{
public:
  enum class Command
  {
    AllowActiveTurn,
    DropActiveTurn,
  };

  explicit CbPublishCloudTurnPlaybackControl(Command command);

  void onEntry() override;

private:
  Command command_;
  cl_robot_comm::ClCloudTurnPlaybackControlPub * publisher_ = nullptr;
};

}  // namespace sm_tw
