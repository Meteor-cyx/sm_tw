// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/clients/cl_retrieval/cl_retrieve_service.hpp"
#include "sm_tw/orthogonals/or_retrieval.hpp"

namespace sm_tw
{

void OrRetrieval::onInitialize()
{
  RCLCPP_INFO(getLogger(), "[OrRetrieval] 初始化检索正交区");

  auto retrieve_client = this->createClient<cl_retrieval::ClRetrieveService>();
  (void)retrieve_client;
}

}  // namespace sm_tw
