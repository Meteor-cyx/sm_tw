// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <chrono>

#include <cl_ros2_timer/cl_ros2_timer.hpp>

#include "sm_tw/orthogonals/or_timer.hpp"

using namespace std::chrono_literals;

namespace sm_tw
{

void OrTimer::onInitialize()
{
  this->createClient<cl_ros2_timer::ClRos2Timer>(1s);
}

}  // namespace sm_tw
