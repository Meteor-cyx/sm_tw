// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <cl_ros2_timer/client_behaviors/cb_timer_countdown_once.hpp>

#include "sm_tw/client_behaviors/common/cb_publish_cloud_playback_enabled.hpp"
#include "sm_tw/orthogonals/or_robot_comm.hpp"
#include "sm_tw/orthogonals/or_timer.hpp"
#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/ss_wakeup_inner_states/sti_end_match.hpp"

namespace sm_tw::SS_WAKEUP::inner_states
{

void StiEndMatch::staticConfigure()
{
  configure_orthogonal<sm_tw::OrRobotComm, sm_tw::CbPublishCloudPlaybackEnabled>(false);
  configure_orthogonal<sm_tw::OrTimer, cl_ros2_timer::CbTimerCountdownOnce>(5);
}

void StiEndMatch::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StiEndMatch] Waiting up to 5s for further interaction intent...");
}

}  // namespace sm_tw::SS_WAKEUP::inner_states
