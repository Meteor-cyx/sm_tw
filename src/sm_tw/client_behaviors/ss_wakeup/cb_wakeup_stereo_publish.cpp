// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/ss_wakeup/cb_wakeup_stereo_publish.hpp"

#include "sm_tw/clients/cl_vision/cl_stereo_codec_manager.hpp"
#include "sm_tw/clients/cl_vision/cl_stereo_jpeg_buffer_publisher.hpp"

namespace sm_tw
{

void CbWakeupStereoPublish::onEntry()
{
  this->requiresClient(codec_manager_);
  this->requiresClient(jpeg_buffer_publisher_);

  if (!codec_manager_->ensureStarted())
  {
    RCLCPP_ERROR(
      getLogger(),
      "[CbWakeupStereoPublish] Failed to start stereo codec; skip jpeg replay/publish");
    return;
  }

  jpeg_buffer_publisher_->startPublishingWithBurstReplay();
  RCLCPP_INFO(getLogger(), "[CbWakeupStereoPublish] Wakeup stereo publish enabled");
}

void CbWakeupStereoPublish::onExit()
{
  jpeg_buffer_publisher_->stopPublishing();
  codec_manager_->stopAll();
  RCLCPP_INFO(getLogger(), "[CbWakeupStereoPublish] Wakeup stereo publish stopped");
}

}  // namespace sm_tw
