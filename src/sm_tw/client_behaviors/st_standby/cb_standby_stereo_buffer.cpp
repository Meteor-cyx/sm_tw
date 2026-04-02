// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/st_standby/cb_standby_stereo_buffer.hpp"

#include "sm_tw/clients/cl_vision/cl_stereo_codec_manager.hpp"
#include "sm_tw/clients/cl_vision/cl_stereo_jpeg_buffer_publisher.hpp"

namespace sm_tw
{

void CbStandbyStereoBuffer::onEntry()
{
  this->requiresClient(codec_manager_);
  this->requiresClient(jpeg_buffer_publisher_);

  if (!codec_manager_->ensureStarted())
  {
    RCLCPP_ERROR(
      getLogger(),
      "[CbStandbyStereoBuffer] Failed to start stereo codec; buffering may remain stale");
  }

  jpeg_buffer_publisher_->startBufferingOnly();
  RCLCPP_INFO(getLogger(), "[CbStandbyStereoBuffer] Standby buffering enabled");
}

void CbStandbyStereoBuffer::onExit()
{
  RCLCPP_INFO(getLogger(), "[CbStandbyStereoBuffer] Standby buffering behavior exit");
}

}  // namespace sm_tw
