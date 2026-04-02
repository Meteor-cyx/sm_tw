// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <lifecyclenode_client/lifecyclenode_client.hpp>

#include "sm_tw/clients/cl_vision/cl_stereo_codec_manager.hpp"
#include "sm_tw/clients/cl_vision/cl_stereo_jpeg_buffer_publisher.hpp"
#include "sm_tw/orthogonals/or_vision.hpp"

namespace sm_tw
{

void OrVision::onInitialize()
{
  this->createClient<cl_lifecyclenode::ClLifecycleNode>("vision_processing_node");
  this->createClient<cl_vision::ClStereoCodecManager>();
  this->createClient<cl_vision::ClStereoJpegBufferPublisher>();
  // client->createComponent<sm_tw::components::CpVisionSensor>();
}

}  // namespace sm_tw
