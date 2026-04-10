// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <mutex>
#include <string>
#include <unordered_set>

#include <boost/signals2/connection.hpp>
#include <rclcpp/rclcpp.hpp>
#include <robot_msg/msg/cloud_playback_finished.hpp>
#include <smacc2/smacc_client.hpp>
#include <smacc2/smacc_state_machine.hpp>
#include <smacc2/smacc_signal.hpp>

namespace sm_tw::cl_robot_comm
{

class ClCloudPlaybackFinishedSub : public smacc2::ISmaccClient
{
public:
  using MessageType = robot_msg::msg::CloudPlaybackFinished;

  void onInitialize() override
  {
    rclcpp::SensorDataQoS qos;
    qos.keep_last(10);

    sub_ = this->getNode()->create_subscription<MessageType>(
      "/cloud_playback_finished", qos,
      [this](const MessageType::SharedPtr msg) { this->messageCallback(*msg); });
  }

  template <typename T>
  boost::signals2::connection onMessageReceived(
    void (T::*callback)(const MessageType &), T * object)
  {
    return this->getStateMachine()->createSignalConnection(onMessageReceived_, callback, object);
  }

  bool hasCachedTurnFinished(const std::string & turn_id) const
  {
    std::lock_guard<std::mutex> lock(mutex_);
    return finished_turns_.count(turn_id) > 0U;
  }

private:
  void messageCallback(const MessageType & msg)
  {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      finished_turns_.insert(msg.turn_id);
    }
    onMessageReceived_(msg);
  }

  rclcpp::Subscription<MessageType>::SharedPtr sub_;
  smacc2::SmaccSignal<void(const MessageType &)> onMessageReceived_;
  mutable std::mutex mutex_;
  std::unordered_set<std::string> finished_turns_;
};

}  // namespace sm_tw::cl_robot_comm
