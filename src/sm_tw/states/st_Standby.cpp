// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/sm_tw.hpp"
#include "sm_tw/client_behaviors/common/cb_publish_cloud_playback_enabled.hpp"
#include "sm_tw/client_behaviors/st_standby/cb_standby_stereo_buffer.hpp"
#include "sm_tw/client_behaviors/st_standby/cb_passive_wake_watcher.hpp"
#include "sm_tw/orthogonals/or_robot_comm.hpp"
#include "sm_tw/orthogonals/or_user_manager.hpp"
#include "sm_tw/orthogonals/or_vision.hpp"
#include "sm_tw/states/st_Standby.hpp"

namespace sm_tw
{

void StStandby::staticConfigure()
{
  configure_orthogonal<OrVision, CbStandbyStereoBuffer>();
  configure_orthogonal<OrRobotComm, CbPublishCloudPlaybackEnabled>(false);
  configure_orthogonal<OrUserManager, CbPassiveWakeWatcher>();
}

void StStandby::runtimeConfigure() {}

void StStandby::onEntry()
{
  auto & sm = this->context<SmTw>();
  sm.active_turn_id.clear();
  sm.pending_interrupt_reason.clear();
  sm.pending_interrupt_chunks.clear();
  sm.pending_interrupt_window.clear();

  RCLCPP_INFO(getLogger(), "[StStandby] 待机开始");
}

void StStandby::onExit()
{
  RCLCPP_INFO(getLogger(), "[StStandby] 待机结束");
}

}  // namespace sm_tw
