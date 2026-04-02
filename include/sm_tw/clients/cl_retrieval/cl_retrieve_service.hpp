// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <robot_msg/srv/retrieve_response.hpp>
#include <smacc2/client_bases/smacc_service_client.hpp>

#include <algorithm>
#include <chrono>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace sm_tw::cl_retrieval
{

struct RetrievedEntry
{
  std::string entry_id;
  std::string audio_path;
  std::string action_id;
  float score = 0.0F;
};

class ClRetrieveService
  : public smacc2::client_bases::SmaccServiceClient<robot_msg::srv::RetrieveResponse>
{
public:
  using RetrievedEntries = std::vector<RetrievedEntry>;
  using RetrieveCallback = std::function<void(RetrievedEntries)>;

  ClRetrieveService()
  : SmaccServiceClient<robot_msg::srv::RetrieveResponse>("/source_builder/retrieve")
  {
  }

  RetrievedEntries retrieve(
    const std::vector<std::string> & extra_tokens, int top_k = 5,
    std::chrono::milliseconds wait_timeout = std::chrono::milliseconds(1500))
  {
    if (!client_->wait_for_service(wait_timeout))
    {
      RCLCPP_WARN(getLogger(), "[ClRetrieveService] service not available");
      return {};
    }

    auto request = std::make_shared<robot_msg::srv::RetrieveResponse::Request>();
    request->top_k = top_k;
    request->extra_tokens = extra_tokens;

    auto response = this->call(request);
    if (!response)
    {
      RCLCPP_WARN(getLogger(), "[ClRetrieveService] null retrieve response");
      return {};
    }

    return buildEntries(*response);
  }

  void retrieveAsync(
    const std::vector<std::string> & extra_tokens, int top_k, RetrieveCallback callback,
    std::chrono::milliseconds wait_timeout = std::chrono::milliseconds(1500))
  {
    using ServiceClient = rclcpp::Client<robot_msg::srv::RetrieveResponse>;
    using SharedFuture = typename ServiceClient::SharedFuture;

    if (!client_->wait_for_service(wait_timeout))
    {
      RCLCPP_WARN(getLogger(), "[ClRetrieveService] service not available for async call");
      if (callback)
      {
        callback({});
      }
      return;
    }

    auto request = std::make_shared<robot_msg::srv::RetrieveResponse::Request>();
    request->top_k = top_k;
    request->extra_tokens = extra_tokens;

    client_->async_send_request(
      request,
      [callback](SharedFuture future)
      {
        auto response = future.get();
        if (!callback)
        {
          return;
        }

        if (!response)
        {
          callback({});
          return;
        }

        callback(buildEntries(*response));
      });
  }

private:
  static RetrievedEntries buildEntries(const robot_msg::srv::RetrieveResponse::Response & response)
  {
    const std::size_t result_count = std::max(
      std::max(response.entry_ids.size(), response.audio_paths.size()),
      std::max(response.action_ids.size(), response.scores.size()));

    RetrievedEntries entries;
    entries.reserve(result_count);

    for (std::size_t index = 0; index < result_count; ++index)
    {
      RetrievedEntry entry;
      if (index < response.entry_ids.size())
      {
        entry.entry_id = response.entry_ids[index];
      }
      if (index < response.audio_paths.size())
      {
        entry.audio_path = response.audio_paths[index];
      }
      if (index < response.action_ids.size())
      {
        entry.action_id = response.action_ids[index];
      }
      if (index < response.scores.size())
      {
        entry.score = response.scores[index];
      }
      entries.push_back(std::move(entry));
    }

    return entries;
  }
};

}  // namespace sm_tw::cl_retrieval
