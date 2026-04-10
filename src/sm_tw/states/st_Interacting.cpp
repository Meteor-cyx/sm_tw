// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <boost/mpl/list.hpp>

#include "sm_tw/client_behaviors/common/cb_publish_cloud_turn_playback_control.hpp"
#include "sm_tw/client_behaviors/st_interacting/cb_interaction_interrupt_watcher.hpp"
#include "sm_tw/client_behaviors/st_interacting/cb_wait_cloud_playback_finished.hpp"
#include "sm_tw/client_behaviors/st_interacting/cb_wait_cloud_reply_end.hpp"
#include "sm_tw/orthogonals/or_robot_comm.hpp"
#include "sm_tw/orthogonals/or_user_manager.hpp"
#include "sm_tw/sm_tw.hpp"
#include "sm_tw/states/st_Interacting.hpp"

namespace sm_tw
{

void StInteracting::staticConfigure()
{
  static_createStateReactor<
    smacc2::state_reactors::SrAllEventsGo,
    ev2::EvInteractionFinished,
    boost::mpl::list<ev2::EvCloudSessionFinished, ev2::EvCloudPlaybackFinished>>();

  configure_orthogonal<
    OrRobotComm, CbPublishCloudTurnPlaybackControl>(
    CbPublishCloudTurnPlaybackControl::Command::AllowActiveTurn);
  configure_orthogonal<OrRobotComm, CbWaitCloudPlaybackFinished>();
  configure_orthogonal<OrRobotComm, CbWaitCloudReplyEnd>();
  configure_orthogonal<OrUserManager, CbInteractionInterruptWatcher>();
}

void StInteracting::runtimeConfigure() {}

void StInteracting::onEntry()
{
  RCLCPP_INFO(getLogger(), "[StInteracting] 交互开始");
}

void StInteracting::onExit()
{
  auto & sm = this->context<SmTw>();
  sm.active_turn_id.clear();
  sm.active_turn_kind = TurnKind::WAKEUP;

  RCLCPP_INFO(getLogger(), "[StInteracting] 交互结束");
}

}  // namespace sm_tw
