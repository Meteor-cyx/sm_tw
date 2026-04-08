// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <cl_ros2_timer/client_behaviors/cb_timer_countdown_once.hpp>

#include "sm_tw/client_behaviors/common/cb_publish_cloud_playback_enabled.hpp"
#include "sm_tw/client_behaviors/ss_wakeup/cb_wait_cloud_reply_started.hpp"
#include "sm_tw/orthogonals/or_robot_comm.hpp"
#include "sm_tw/orthogonals/or_timer.hpp"
#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/ss_wakeup_inner_states/sti_cloud_inference.hpp"

namespace sm_tw::SS_WAKEUP::inner_states
{

void StiCloudInference::staticConfigure()
{
  configure_orthogonal<OrRobotComm, CbPublishCloudPlaybackEnabled>(false);
  configure_orthogonal<OrRobotComm, CbWaitCloudReplyStarted>();
  configure_orthogonal<OrTimer, cl_ros2_timer::CbTimerCountdownOnce>(sm_tw::cloud_timeout_ticks);
}

void StiCloudInference::onEntry()
{
  RCLCPP_INFO(
    getLogger(),
    "[StiCloudInference] Waiting CloudTurn reply_started feedback (timeout: %llds)...",
    static_cast<long long>(sm_tw::cloud_timeout_ticks));
}

}  // namespace sm_tw::SS_WAKEUP::inner_states
