// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/ss_wakeup/cb_wakeup_match.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_action_client.hpp"
#include "sm_tw/clients/cl_user_manager/cl_user_asr_pub.hpp"
#include "sm_tw/clients/cl_user_manager/cl_user_state_sub.hpp"
#include "sm_tw/events/events.hpp"
#include "sm_tw/sm_tw.hpp"

#include <atomic>
#include <chrono>

namespace sm_tw
{

namespace
{

std::atomic<uint64_t> g_turn_counter{0};

}  // namespace

CbWakeupMatch::CbWakeupMatch() = default;

CbWakeupMatch::CbWakeupMatch(const Params & params)
: params_(params)
{
}

void CbWakeupMatch::onEntry()
{
  const auto now = std::chrono::steady_clock::now();
  auto * sm = dynamic_cast<SmTw *>(this->getStateMachine());
  finished_ = false;
  snapshot_captured_ = false;
  last_is_speaking_ = false;
  entry_time_ = now;
  last_asr_activity_time_ = now;
  has_post_entry_asr_ = false;
  end_of_turn_published_ = false;
  snapshot_queue_.clear();
  live_queue_.clear();
  last_window_.clear();
  turn_id_.clear();
  interrupt_reason_.clear();
  buffered_tail_.reset();
  if (sm != nullptr)
  {
    sm->active_turn_id.clear();
  }

  RCLCPP_INFO(getLogger(), "[CbWakeupMatch] start");
  this->requiresClient(subscriber_);
  this->requiresClient(publisher_client_);
  this->requiresClient(turn_action_client_);

  if (subscriber_ == nullptr || publisher_client_ == nullptr || turn_action_client_ == nullptr)
  {
    RCLCPP_ERROR(getLogger(), "[CbWakeupMatch] Missing required client(s)");
    this->postEvent<ev2::EvSessionStartFailed>();
    return;
  }

  turn_id_ = buildTurnId();
  if (sm != nullptr)
  {
    sm->active_turn_id = turn_id_;
  }

  if (!turn_action_client_->sendTurnGoal(turn_id_, interrupt_reason_))
  {
    RCLCPP_ERROR(getLogger(), "[CbWakeupMatch] Failed to send CloudTurn goal: turn=%s", turn_id_.c_str());
    if (sm != nullptr)
    {
      sm->active_turn_id.clear();
    }
    this->postEvent<ev2::EvSessionStartFailed>();
    return;
  }

  RCLCPP_INFO(
    getLogger(), "[CbWakeupMatch] CloudTurn goal sent: turn=%s interrupt_reason=%s",
    turn_id_.c_str(), interrupt_reason_.c_str());
  subscriber_->onMessageReceived(&CbWakeupMatch::onUserStateReceived, this);
}

void CbWakeupMatch::onExit()
{
  RCLCPP_INFO(getLogger(), "[CbWakeupMatch] stop");
}

void CbWakeupMatch::onUserStateReceived(const robot_msg::msg::UserState & msg)
{
  if (finished_)
  {
    return;
  }

  if (params_.user_id_filter >= 0 && msg.user_id != params_.user_id_filter)
  {
    return;
  }

  last_is_speaking_ = msg.is_speaking;

  std::vector<std::string> window(
    msg.recent_speech_texts.begin(), msg.recent_speech_texts.end());

  RCLCPP_INFO(
    getLogger(),
    "[CbWakeupMatch] UserState received: recent_speech_texts=%zu, is_speaking=%s",
    window.size(), last_is_speaking_ ? "true" : "false");

  if (!snapshot_captured_)
  {
    captureSnapshot(window);
    publishPending();
    tryFinish();
    return;
  }

  size_t added = appendLiveFromWindow(window);
  if (added > 0)
  {
    has_post_entry_asr_ = true;
    last_asr_activity_time_ = std::chrono::steady_clock::now();
    RCLCPP_INFO(
      getLogger(),
      "[CbWakeupMatch] Detected %zu post-entry ASR item(s); idle timer reset",
      added);
  }

  last_window_ = window;

  publishPending();
  tryFinish();
}

void CbWakeupMatch::captureSnapshot(const std::vector<std::string> & window)
{
  snapshot_queue_.assign(window.begin(), window.end());
  last_window_ = window;
  snapshot_captured_ = true;
}

size_t CbWakeupMatch::appendLiveFromWindow(const std::vector<std::string> & window)
{
  size_t appended = 0;
  size_t overlap = computeOverlap(last_window_, window);
  for (size_t i = overlap; i < window.size(); ++i)
  {
    live_queue_.push_back(window[i]);
    appended++;
  }
  return appended;
}

size_t CbWakeupMatch::computeOverlap(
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

bool CbWakeupMatch::hasQueuedChunks() const
{
  return !snapshot_queue_.empty() || !live_queue_.empty();
}

std::string CbWakeupMatch::popNextChunk()
{
  if (!snapshot_queue_.empty())
  {
    std::string chunk = snapshot_queue_.front();
    snapshot_queue_.pop_front();
    return chunk;
  }

  std::string chunk = live_queue_.front();
  live_queue_.pop_front();
  return chunk;
}

void CbWakeupMatch::publishPending()
{
  if (!publisher_client_)
  {
    return;
  }

  while (hasQueuedChunks())
  {
    auto next_chunk = popNextChunk();
    if (buffered_tail_.has_value())
    {
      publisher_client_->publishText(turn_id_, *buffered_tail_, false, interrupt_reason_);
    }
    buffered_tail_ = std::move(next_chunk);
  }
}

void CbWakeupMatch::tryFinish()
{
  const auto now = std::chrono::steady_clock::now();
  const auto idle_anchor = has_post_entry_asr_ ? last_asr_activity_time_ : entry_time_;
  const auto idle_ms =
    std::chrono::duration_cast<std::chrono::milliseconds>(now - idle_anchor).count();

  RCLCPP_INFO(
    getLogger(),
    "[CbWakeupMatch] tryFinish: snapshot_captured=%s, snapshot_queue=%zu, live_queue=%zu, "
    "has_post_entry_asr=%s, idle_ms=%lld/%d, last_is_speaking=%s",
    snapshot_captured_ ? "true" : "false", snapshot_queue_.size(), live_queue_.size(),
    has_post_entry_asr_ ? "true" : "false", static_cast<long long>(idle_ms),
    params_.asr_idle_timeout_ms, last_is_speaking_ ? "true" : "false");

  if (!snapshot_captured_)
  {
    return;
  }

  if (!snapshot_queue_.empty() || !live_queue_.empty())
  {
    return;
  }

  if (idle_ms >= params_.asr_idle_timeout_ms)
  {
    if (!end_of_turn_published_ && buffered_tail_.has_value())
    {
      publisher_client_->publishText(turn_id_, *buffered_tail_, true, interrupt_reason_);
      buffered_tail_.reset();
      end_of_turn_published_ = true;
    }

    finished_ = true;
    RCLCPP_INFO(
      getLogger(),
      "[CbWakeupMatch] Finish conditions satisfied after %lldms idle, posting transition event",
      static_cast<long long>(idle_ms));
    RCLCPP_INFO(getLogger(), "[CbWakeupMatch] Posting EvWakeupMatchFinished");
    this->postEvent<ev2::EvWakeupMatchFinished>();
  }
}

std::string CbWakeupMatch::buildTurnId() const
{
  const auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
    std::chrono::system_clock::now().time_since_epoch()).count();
  const auto seq = ++g_turn_counter;
  return "turn-" + std::to_string(now_ms) + "-" + std::to_string(seq);
}

}  // namespace sm_tw
