// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/client_behaviors/common/cb_publish_cloud_playback_enabled.hpp"
#include "sm_tw/clients/cl_robot_comm/cl_cloud_playback_enabled_pub.hpp"

namespace sm_tw
{

CbPublishCloudPlaybackEnabled::CbPublishCloudPlaybackEnabled(bool enabled)
: enabled_(enabled)
{
}

void CbPublishCloudPlaybackEnabled::onEntry()
{
  this->requiresClient(publisher_);
  publisher_->publishEnabled(enabled_);
}

}  // namespace sm_tw
