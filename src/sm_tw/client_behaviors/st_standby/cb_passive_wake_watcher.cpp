// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <cstdint>

#include "sm_tw/client_behaviors/st_standby/cb_passive_wake_watcher.hpp"
#include "sm_tw/clients/cl_user_manager/cl_user_state_sub.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

void CbPassiveWakeWatcher::onEntry()
{
  RCLCPP_INFO(getLogger(), "[CbPassiveWakeWatcher] 启动被动唤醒监听");

  this->requiresClient(subscriber_);

  if (user_state_connection_.connected())
  {
    user_state_connection_.disconnect();
  }

  user_state_connection_ =
    subscriber_->onMessageReceived(&CbPassiveWakeWatcher::onUserStateReceived, this);
}

void CbPassiveWakeWatcher::onExit()
{
  if (user_state_connection_.connected())
  {
    user_state_connection_.disconnect();
  }

  RCLCPP_INFO(getLogger(), "[CbPassiveWakeWatcher] 卸载被动唤醒监听");
}

void CbPassiveWakeWatcher::onUserStateReceived(const robot_msg::msg::UserState & msg)
{
//   RCLCPP_INFO(
//     getLogger(),
//     "[CbPassiveWakeWatcher] 收到 UserState: is_in_fov=%s gaze_sustained_frame=%d",
//     msg.is_in_fov ? "true" : "false", msg.gaze_sustained_frame);
  evaluateAndPost(msg);
}

void CbPassiveWakeWatcher::evaluateAndPost(const robot_msg::msg::UserState & msg)
{
  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  auto prepareWakeupRoute = [this, sm]()
    {
      if (sm != nullptr)
      {
        sm->entry_reason = EntryReason::WAKEUP;
      }
      else
      {
        RCLCPP_WARN(
          getLogger(), "[CbPassiveWakeWatcher] Failed to access SmTw state machine");
      }
    };

  const bool has_prerequisites = msg.is_in_fov && msg.gaze_sustained_frame > 0;
  const bool av_fusion_ready =
    has_prerequisites && msg.gaze_sustained_frame >= AV_FUSION_FRAMES &&
    msg.is_lip_moving && !msg.recent_speech_texts.empty();

  constexpr uint8_t WAVE_EVENT = 1;
  const bool gesture_ready =
    has_prerequisites && msg.gaze_sustained_frame >= GESTURE_GAZE_FRAMES &&
    msg.last_event == WAVE_EVENT;

  const bool gaze_ready =
    has_prerequisites && msg.gaze_sustained_frame >= LONG_GAZE_FRAMES;

  if (av_fusion_ready)
  {
    prepareWakeupRoute();
    RCLCPP_INFO(
      getLogger(),
      "[CbPassiveWakeWatcher] 注视(%d帧) + 唇动 + ASR有文本 → 发射 EvWakeByAVFusion",
      msg.gaze_sustained_frame);
    this->postEvent<ev2::EvWakeByAVFusion>();
  }
  else if (gesture_ready)
  {
    prepareWakeupRoute();
    RCLCPP_INFO(
      getLogger(),
      "[CbPassiveWakeWatcher] 注视(%d帧) + 挥手 → 发射 EvWakeByGesture",
      msg.gaze_sustained_frame);
    this->postEvent<ev2::EvWakeByGesture>();
  }
  else if (gaze_ready)
  {
    prepareWakeupRoute();
    RCLCPP_INFO(
      getLogger(),
      "[CbPassiveWakeWatcher] 持续注视 %d 帧(%.1fs) → 发射 EvWakeByGaze",
      msg.gaze_sustained_frame, msg.gaze_sustained_frame / 10.0);
    this->postEvent<ev2::EvWakeByGaze>();
  }
}

}  // namespace sm_tw
