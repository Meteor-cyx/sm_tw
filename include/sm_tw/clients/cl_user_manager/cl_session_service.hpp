// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/client_bases/smacc_service_client.hpp>
#include <robot_msg/srv/session_control.hpp>

#include <chrono>
#include <string>

namespace sm_tw::cl_user_manager
{

class ClSessionService
  : public smacc2::client_bases::SmaccServiceClient<robot_msg::srv::SessionControl>
{
public:
  ClSessionService()
    : SmaccServiceClient<robot_msg::srv::SessionControl>("session_control")
  {}

  /// Start a new gRPC session. Returns session_id, or empty string on failure.
  std::string startSession(const std::string& robot_id)
  {
    if (!client_->wait_for_service(std::chrono::seconds(2)))
    {
      RCLCPP_ERROR(getLogger(), "[ClSessionService] service not available");
      return "";
    }
    auto req = std::make_shared<robot_msg::srv::SessionControl::Request>();
    req->command = "start";
    req->robot_id = robot_id;
    auto res = this->call(req);
    if (res && res->success)
    {
      return res->session_id;
    }
    RCLCPP_ERROR(
      getLogger(), "[ClSessionService] startSession failed: %s",
      res ? res->error_msg.c_str() : "null response");
    return "";
  }

  /// End an active gRPC session. Returns true on success.
  bool endSession(const std::string& session_id)
  {
    if (!client_->wait_for_service(std::chrono::seconds(2)))
    {
      RCLCPP_ERROR(getLogger(), "[ClSessionService] service not available for end");
      return false;
    }
    auto req = std::make_shared<robot_msg::srv::SessionControl::Request>();
    req->command = "end";
    req->session_id = session_id;
    auto res = this->call(req);
    return res && res->success;
  }

  /// End an active gRPC session without blocking the caller thread.
  void endSessionAsync(const std::string& session_id)
  {
    using ServiceClient = rclcpp::Client<robot_msg::srv::SessionControl>;
    using SharedFuture = typename ServiceClient::SharedFuture;

    if (!client_->service_is_ready())
    {
      RCLCPP_ERROR(getLogger(), "[ClSessionService] service not available for async end");
      return;
    }

    auto req = std::make_shared<robot_msg::srv::SessionControl::Request>();
    req->command = "end";
    req->session_id = session_id;
    client_->async_send_request(
      req,
      [this, session_id](SharedFuture future)
      {
        auto res = future.get();
        if (res && res->success)
        {
          RCLCPP_INFO(
            getLogger(), "[ClSessionService] endSessionAsync succeeded: %s",
            session_id.c_str());
        }
        else
        {
          RCLCPP_ERROR(
            getLogger(), "[ClSessionService] endSessionAsync failed: %s",
            res ? res->error_msg.c_str() : "null response");
        }
      });
  }
};

}  // namespace sm_tw::cl_user_manager
