// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/common/cb_publish_cloud_turn_playback_control.hpp"

#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_playback_control_pub.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

CbPublishCloudTurnPlaybackControl::CbPublishCloudTurnPlaybackControl(Command command)
: command_(command)
{
}

void CbPublishCloudTurnPlaybackControl::onEntry()
{
  this->requiresClient(publisher_);
  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (publisher_ == nullptr || sm == nullptr || sm->active_turn_id.empty())
  {
    return;
  }

  const auto command =
    command_ == Command::AllowActiveTurn ?
    robot_msg::msg::CloudTurnPlaybackControl::ALLOW :
    robot_msg::msg::CloudTurnPlaybackControl::DROP;
  publisher_->publishCommand(sm->active_turn_id, command);
}

}  // namespace sm_tw
