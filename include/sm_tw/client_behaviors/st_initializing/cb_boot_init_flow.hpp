// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc_asynchronous_client_behavior.hpp>

#include <chrono>

namespace sm_tw
{
namespace cl_retrieval
{
class ClRetrieveService;
}

class CbBootInitFlow : public smacc2::SmaccAsyncClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  bool waitPlaceholderWindow(std::chrono::milliseconds duration);

  cl_retrieval::ClRetrieveService * retrieve_client_ = nullptr;
};

}  // namespace sm_tw
