// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <robot_msg/msg/user_state.hpp>

#include <boost/signals2/connection.hpp>

namespace sm_tw
{
namespace cl_user_manager
{
class ClUserStateSubscribers;
}

class CbPassiveWakeWatcher : public smacc2::SmaccClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  static constexpr int AV_FUSION_FRAMES = 10;
  static constexpr int GESTURE_GAZE_FRAMES = 10;
  static constexpr int LONG_GAZE_FRAMES = 50;

  void onUserStateReceived(const robot_msg::msg::UserState & msg);
  void evaluateAndPost(const robot_msg::msg::UserState & msg);

  cl_user_manager::ClUserStateSubscribers * subscriber_ = nullptr;
  boost::signals2::scoped_connection user_state_connection_;
};

}  // namespace sm_tw
