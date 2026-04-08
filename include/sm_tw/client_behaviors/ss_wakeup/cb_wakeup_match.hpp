// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

#include <robot_msg/msg/user_state.hpp>
#include <algorithm>
#include <chrono>
#include <deque>
#include <optional>
#include <string>
#include <vector>

namespace sm_tw
{
namespace cl_user_manager
{
class ClUserStateSubscribers;
class ClUserAsrPublisher;
}

namespace cl_robot_comm
{
class ClCloudTurnActionClient;
}

class CbWakeupMatch : public smacc2::SmaccClientBehavior
{
public:
  struct Params
  {
    int user_id_filter = -1;
    int asr_idle_timeout_ms = 1500;
  };

  CbWakeupMatch();
  explicit CbWakeupMatch(const Params & params);

  void onEntry() override;
  void onExit() override;

private:
  void onUserStateReceived(const robot_msg::msg::UserState & msg);
  void captureSnapshot(const std::vector<std::string> & window);
  size_t appendLiveFromWindow(const std::vector<std::string> & window);
  size_t computeOverlap(
    const std::vector<std::string> & previous,
    const std::vector<std::string> & current) const;
  bool hasQueuedChunks() const;
  std::string popNextChunk();
  void publishPending();
  void tryFinish();
  std::string buildTurnId() const;

  cl_user_manager::ClUserStateSubscribers * subscriber_ = nullptr;
  cl_user_manager::ClUserAsrPublisher * publisher_client_ = nullptr;
  cl_robot_comm::ClCloudTurnActionClient * turn_action_client_ = nullptr;
  std::string turn_id_;
  std::string interrupt_reason_;
  Params params_{};
  bool finished_ = false;
  bool snapshot_captured_ = false;
  bool last_is_speaking_ = false;
  std::chrono::steady_clock::time_point entry_time_{};
  std::chrono::steady_clock::time_point last_asr_activity_time_{};
  bool has_post_entry_asr_ = false;
  bool end_of_turn_published_ = false;
  std::deque<std::string> snapshot_queue_;
  std::deque<std::string> live_queue_;
  std::vector<std::string> last_window_;
  std::optional<std::string> buffered_tail_;
};

}  // namespace sm_tw
