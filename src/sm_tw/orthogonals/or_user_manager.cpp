// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <lifecyclenode_client/lifecyclenode_client.hpp>

#include "sm_tw/clients/cl_user_manager/cl_session_service.hpp"
#include "sm_tw/clients/cl_user_manager/cl_user_asr_pub.hpp"
#include "sm_tw/clients/cl_user_manager/cl_user_state_sub.hpp"
#include "sm_tw/orthogonals/or_user_manager.hpp"

namespace sm_tw
{

void OrUserManager::onInitialize()
{
  RCLCPP_INFO(getLogger(), "[OrUserManager] 初始化主人类用户管理正交区");

  auto data_client = this->createClient<cl_user_manager::ClUserStateSubscribers>();
  auto pub_client = this->createClient<cl_user_manager::ClUserAsrPublisher>();
  auto session_client = this->createClient<cl_user_manager::ClSessionService>();
  auto control_client = this->createClient<cl_lifecyclenode::ClLifecycleNode>(
    "user_state_manager");

  (void)data_client;
  (void)pub_client;
  (void)session_client;
  (void)control_client;
}

}  // namespace sm_tw
