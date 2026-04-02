// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <mutex>
#include <optional>

#include <boost/signals2/connection.hpp>
#include <rclcpp/rclcpp.hpp>
#include <robot_msg/msg/cloud_session_reply_started.hpp>
#include <smacc2/smacc_client.hpp>
#include <smacc2/smacc_signal.hpp>

namespace sm_tw::cl_robot_comm
{

class ClCloudSessionReplyStartedSub : public smacc2::ISmaccClient
{
public:
  using MessageType = robot_msg::msg::CloudSessionReplyStarted;

  ClCloudSessionReplyStartedSub() = default;
  ~ClCloudSessionReplyStartedSub() override = default;

  void onInitialize() override
  {
    rclcpp::SensorDataQoS qos;
    qos.keep_last(10);

    sub_ = this->getNode()->create_subscription<MessageType>(
      "/cloud_session_reply_started", qos,
      [this](const MessageType::SharedPtr msg) { this->messageCallback(*msg); });
  }

  template <typename T>
  boost::signals2::connection onMessageReceived(
    void (T::*callback)(const MessageType &), T * object)
  {
    return this->getStateMachine()->createSignalConnection(onMessageReceived_, callback, object);
  }

  bool hasCachedSessionStarted(const std::string & session_id) const
  {
    std::lock_guard<std::mutex> lock(mutex_);
    return last_msg_.has_value() && last_msg_->session_id == session_id;
  }

private:
  void messageCallback(const MessageType & msg)
  {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      last_msg_ = msg;
    }
    onMessageReceived_(msg);
  }

  rclcpp::Subscription<MessageType>::SharedPtr sub_;
  smacc2::SmaccSignal<void(const MessageType &)> onMessageReceived_;
  mutable std::mutex mutex_;
  std::optional<MessageType> last_msg_;
};

}  // namespace sm_tw::cl_robot_comm
