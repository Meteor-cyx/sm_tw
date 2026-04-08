// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_interacting/cb_interaction_interrupt_watcher.hpp"

#include <algorithm>

#include "sm_tw/clients/cl_user_manager/cl_user_state_sub.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

namespace sm_tw
{

void CbInteractionInterruptWatcher::onEntry()
{
  baseline_captured_ = false;
  triggered_ = false;
  last_window_.clear();

  RCLCPP_INFO(getLogger(), "[CbInteractionInterruptWatcher] 启动交互打断监听");

  this->requiresClient(subscriber_);

  if (user_state_connection_.connected())
  {
    user_state_connection_.disconnect();
  }

  user_state_connection_ =
    subscriber_->onMessageReceived(&CbInteractionInterruptWatcher::onUserStateReceived, this);
}

void CbInteractionInterruptWatcher::onExit()
{
  if (user_state_connection_.connected())
  {
    user_state_connection_.disconnect();
  }

  RCLCPP_INFO(getLogger(), "[CbInteractionInterruptWatcher] 卸载交互打断监听");
}

void CbInteractionInterruptWatcher::onUserStateReceived(const robot_msg::msg::UserState & msg)
{
  if (triggered_)
  {
    return;
  }

  std::vector<std::string> window(
    msg.recent_speech_texts.begin(), msg.recent_speech_texts.end());

  if (!baseline_captured_)
  {
    captureBaseline(window);
    return;
  }

  const size_t overlap = computeOverlap(last_window_, window);
  const size_t added = window.size() >= overlap ? window.size() - overlap : 0U;
  const auto added_chunks = extractAddedChunks(last_window_, window);
  last_window_ = window;

  if (added == 0U)
  {
    return;
  }

  const bool interrupt_ready =
    msg.is_in_fov &&
    msg.is_lip_moving &&
    msg.gaze_sustained_frame >= INTERRUPT_GAZE_FRAMES;

  if (!interrupt_ready)
  {
    RCLCPP_INFO(
      getLogger(),
      "[CbInteractionInterruptWatcher] 忽略 ASR delta: added=%zu in_fov=%s lip=%s gaze=%d",
      added,
      msg.is_in_fov ? "true" : "false",
      msg.is_lip_moving ? "true" : "false",
      msg.gaze_sustained_frame);
    return;
  }

  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  if (sm == nullptr)
  {
    RCLCPP_WARN(
      getLogger(), "[CbInteractionInterruptWatcher] Failed to access SmTw state machine");
    return;
  }

  sm->entry_reason = EntryReason::INTERRUPT;
  sm->pending_interrupt_reason = "user_barge_in";
  sm->pending_interrupt_chunks = added_chunks;
  sm->pending_interrupt_window = window;
  triggered_ = true;

  RCLCPP_WARN(
    getLogger(),
    "[CbInteractionInterruptWatcher] 新增 ASR=%zu 且视觉条件成立 -> 发射 EvInteractionInterruptRequested",
    added);
  this->postEvent<ev2::EvInteractionInterruptRequested>();
}

void CbInteractionInterruptWatcher::captureBaseline(const std::vector<std::string> & window)
{
  last_window_ = window;
  baseline_captured_ = true;

  RCLCPP_INFO(
    getLogger(),
    "[CbInteractionInterruptWatcher] 捕获交互基线窗口: recent_speech_texts=%zu",
    window.size());
}

std::vector<std::string> CbInteractionInterruptWatcher::extractAddedChunks(
  const std::vector<std::string> & previous,
  const std::vector<std::string> & current) const
{
  const size_t overlap = computeOverlap(previous, current);
  if (current.size() <= overlap)
  {
    return {};
  }

  return std::vector<std::string>(current.begin() + static_cast<std::ptrdiff_t>(overlap), current.end());
}

size_t CbInteractionInterruptWatcher::computeOverlap(
  const std::vector<std::string> & previous,
  const std::vector<std::string> & current) const
{
  size_t max_overlap = std::min(previous.size(), current.size());
  for (size_t k = max_overlap; k > 0; --k)
  {
    bool match = true;
    for (size_t i = 0; i < k; ++i)
    {
      if (previous[previous.size() - k + i] != current[i])
      {
        match = false;
        break;
      }
    }
    if (match)
    {
      return k;
    }
  }
  return 0;
}

}  // namespace sm_tw
