// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/clients/cl_robot_comm/cl_cloud_turn_action_client.hpp"

#include <chrono>
#include <future>

namespace sm_tw::cl_robot_comm
{

void ClCloudTurnActionClient::onInitialize()
{
  client_ = rclcpp_action::create_client<ActionType>(getNode(), "cloud_turn");
}

bool ClCloudTurnActionClient::sendTurnGoal(
  const std::string & turn_id, const std::string & interrupt_reason)
{
  if (!client_)
  {
    RCLCPP_ERROR(getLogger(), "[ClCloudTurnActionClient] action client not initialized");
    return false;
  }

  if (!client_->wait_for_action_server(std::chrono::seconds(2)))
  {
    RCLCPP_ERROR(getLogger(), "[ClCloudTurnActionClient] cloud_turn action server unavailable");
    return false;
  }

  Goal goal;
  goal.turn_id = turn_id;
  goal.interrupt_reason = interrupt_reason;

  typename rclcpp_action::Client<ActionType>::SendGoalOptions options;
  options.feedback_callback =
    [this](
      const GoalHandle::SharedPtr & goal_handle,
      const std::shared_ptr<const Feedback> feedback)
    {
      this->handleFeedback(goal_handle, feedback);
    };
  options.result_callback =
    [this](const GoalHandle::WrappedResult & result) { this->handleResult(result); };

  auto future = client_->async_send_goal(goal, options);
  if (future.wait_for(std::chrono::seconds(2)) != std::future_status::ready)
  {
    RCLCPP_ERROR(
      getLogger(), "[ClCloudTurnActionClient] timed out waiting goal response: turn=%s",
      turn_id.c_str());
    return false;
  }

  auto goal_handle = future.get();
  if (!goal_handle)
  {
    RCLCPP_ERROR(
      getLogger(), "[ClCloudTurnActionClient] goal rejected: turn=%s", turn_id.c_str());
    return false;
  }

  {
    std::lock_guard<std::mutex> lock(mutex_);
    reply_started_by_turn_.erase(turn_id);
    terminal_state_by_turn_.erase(turn_id);
    goal_to_turn_[rclcpp_action::to_string(goal_handle->get_goal_id())] = turn_id;
  }

  RCLCPP_INFO(
    getLogger(), "[ClCloudTurnActionClient] goal accepted: turn=%s interrupt_reason=%s",
    turn_id.c_str(), interrupt_reason.c_str());
  return true;
}

bool ClCloudTurnActionClient::hasReplyStarted(const std::string & turn_id) const
{
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = reply_started_by_turn_.find(turn_id);
  return it != reply_started_by_turn_.end() && it->second;
}

bool ClCloudTurnActionClient::getTerminalState(
  const std::string & turn_id, std::string & terminal_state) const
{
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = terminal_state_by_turn_.find(turn_id);
  if (it == terminal_state_by_turn_.end())
  {
    return false;
  }

  terminal_state = it->second;
  return true;
}

void ClCloudTurnActionClient::clearTurnState(const std::string & turn_id)
{
  std::lock_guard<std::mutex> lock(mutex_);
  reply_started_by_turn_.erase(turn_id);
  terminal_state_by_turn_.erase(turn_id);
}

void ClCloudTurnActionClient::handleFeedback(
  const GoalHandle::SharedPtr &,
  const std::shared_ptr<const Feedback> feedback)
{
  if (!feedback)
  {
    return;
  }

  if (
    feedback->state == "reply_started" ||
    (feedback->state == "streaming_reply" && feedback->received_cloud_audio_chunks > 0))
  {
    std::lock_guard<std::mutex> lock(mutex_);
    reply_started_by_turn_[feedback->turn_id] = true;
  }

  onFeedbackReceived_(*feedback);
}

void ClCloudTurnActionClient::handleResult(const GoalHandle::WrappedResult & result)
{
  if (!result.result)
  {
    return;
  }

  {
    std::lock_guard<std::mutex> lock(mutex_);
    terminal_state_by_turn_[result.result->turn_id] = result.result->terminal_state;
    goal_to_turn_.erase(rclcpp_action::to_string(result.goal_id));
  }

  onResultReceived_(*result.result);
}

}  // namespace sm_tw::cl_robot_comm
