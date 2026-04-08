// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <boost/signals2/connection.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <robot_msg/action/cloud_turn.hpp>
#include <smacc2/smacc_client.hpp>
#include <smacc2/smacc_state_machine.hpp>
#include <smacc2/smacc_signal.hpp>

#include <mutex>
#include <string>
#include <unordered_map>

namespace sm_tw::cl_robot_comm
{

class ClCloudTurnActionClient : public smacc2::ISmaccClient
{
public:
  using ActionType = robot_msg::action::CloudTurn;
  using Goal = ActionType::Goal;
  using Feedback = ActionType::Feedback;
  using Result = ActionType::Result;
  using GoalHandle = rclcpp_action::ClientGoalHandle<ActionType>;

  ClCloudTurnActionClient() = default;
  ~ClCloudTurnActionClient() override = default;

  void onInitialize() override;

  bool sendTurnGoal(const std::string & turn_id, const std::string & interrupt_reason);

  template <typename T>
  boost::signals2::connection onFeedbackReceived(
    void (T::*callback)(const Feedback &), T * object)
  {
    return this->getStateMachine()->createSignalConnection(onFeedbackReceived_, callback, object);
  }

  template <typename T>
  boost::signals2::connection onResultReceived(
    void (T::*callback)(const Result &), T * object)
  {
    return this->getStateMachine()->createSignalConnection(onResultReceived_, callback, object);
  }

  bool hasReplyStarted(const std::string & turn_id) const;
  bool getTerminalState(const std::string & turn_id, std::string & terminal_state) const;
  void clearTurnState(const std::string & turn_id);

private:
  void handleFeedback(
    const GoalHandle::SharedPtr &,
    const std::shared_ptr<const Feedback> feedback);
  void handleResult(const GoalHandle::WrappedResult & result);

  rclcpp_action::Client<ActionType>::SharedPtr client_;
  smacc2::SmaccSignal<void(const Feedback &)> onFeedbackReceived_;
  smacc2::SmaccSignal<void(const Result &)> onResultReceived_;
  mutable std::mutex mutex_;
  std::unordered_map<std::string, bool> reply_started_by_turn_;
  std::unordered_map<std::string, std::string> terminal_state_by_turn_;
  std::unordered_map<std::string, std::string> goal_to_turn_;
};

}  // namespace sm_tw::cl_robot_comm
