// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/common/cb_publish_cloud_playback_enabled.hpp"
#include "sm_tw/client_behaviors/ss_wakeup/cb_interrupt_collect_match.hpp"
#include "sm_tw/client_behaviors/ss_wakeup/cb_wakeup_stereo_publish.hpp"
#include "sm_tw/orthogonals/or_robot_comm.hpp"
#include "sm_tw/orthogonals/or_user_manager.hpp"
#include "sm_tw/orthogonals/or_vision.hpp"
#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/ss_wakeup_inner_states/sti_interrupt_match.hpp"

namespace sm_tw::SS_WAKEUP::inner_states
{

void StiInterruptMatch::staticConfigure()
{
  configure_orthogonal<OrVision, CbWakeupStereoPublish>();
  configure_orthogonal<OrRobotComm, CbPublishCloudPlaybackEnabled>(false);
  configure_orthogonal<OrUserManager, CbInterruptCollectMatch>();
}

void StiInterruptMatch::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StiInterruptMatch] Collecting interrupt utterance and sending preemptive turn goal");
}

}  // namespace sm_tw::SS_WAKEUP::inner_states
