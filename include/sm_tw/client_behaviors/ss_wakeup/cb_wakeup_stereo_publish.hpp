// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{
namespace cl_vision
{
class ClStereoCodecManager;
class ClStereoJpegBufferPublisher;
}

class CbWakeupStereoPublish : public smacc2::SmaccClientBehavior
{
public:
  void onEntry() override;
  void onExit() override;

private:
  cl_vision::ClStereoCodecManager * codec_manager_ = nullptr;
  cl_vision::ClStereoJpegBufferPublisher * jpeg_buffer_publisher_ = nullptr;
};

}  // namespace sm_tw
