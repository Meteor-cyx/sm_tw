#pragma once

#include <smacc2/smacc.hpp>
#include <smacc2/client_bases/smacc_subscriber_client.hpp>
#include <robot_msg/msg/user_state.hpp>

namespace sm_tw
{
namespace cl_user_manager
{

class ClUserStateSubscribers
  : public smacc2::client_bases::SmaccSubscriberClient<robot_msg::msg::UserState>
{
public:
  using SmaccSubscriberClient =
    smacc2::client_bases::SmaccSubscriberClient<robot_msg::msg::UserState>;

  ClUserStateSubscribers()
  : SmaccSubscriberClient("/user_manager/primary_user_state")
  {
  }

  virtual ~ClUserStateSubscribers() = default;
};

} // namespace cl_user_manager
} // namespace sm_tw
