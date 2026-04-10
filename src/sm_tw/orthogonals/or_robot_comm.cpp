// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/clients/cl_robot_comm/cl_cloud_playback_finished_sub.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_playback_control_pub.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_reply_end_sub.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_reply_started_sub.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_action_client.hpp"
#include "sm_tw/orthogonals/or_robot_comm.hpp"

namespace sm_tw
{

void OrRobotComm::onInitialize()
{
  this->createClient<cl_robot_comm::ClCloudPlaybackFinishedSub>();
  this->createClient<cl_robot_comm::ClCloudTurnPlaybackControlPub>();
  this->createClient<cl_robot_comm::ClCloudTurnReplyEndSub>();
  this->createClient<cl_robot_comm::ClCloudTurnReplyStartedSub>();
  this->createClient<cl_robot_comm::ClCloudTurnActionClient>();
}

}  // namespace sm_tw
