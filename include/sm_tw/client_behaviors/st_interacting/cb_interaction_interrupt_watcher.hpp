// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <robot_msg/msg/user_state.hpp>

#include <boost/signals2/connection.hpp>

#include <string>
#include <vector>

namespace sm_tw
{
namespace cl_user_manager
{
class ClUserStateSubscribers;
}

class CbInteractionInterruptWatcher : public smacc2::SmaccClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  static constexpr int INTERRUPT_GAZE_FRAMES = 10;

  void onUserStateReceived(const robot_msg::msg::UserState & msg);
  void captureBaseline(const std::vector<std::string> & window);
  std::vector<std::string> extractAddedChunks(
    const std::vector<std::string> & previous,
    const std::vector<std::string> & current) const;
  size_t computeOverlap(
    const std::vector<std::string> & previous,
    const std::vector<std::string> & current) const;

  cl_user_manager::ClUserStateSubscribers * subscriber_ = nullptr;
  boost::signals2::scoped_connection user_state_connection_;
  bool baseline_captured_ = false;
  bool triggered_ = false;
  std::vector<std::string> last_window_;
};

}  // namespace sm_tw
