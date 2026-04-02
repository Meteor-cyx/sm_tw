// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <lifecyclenode_client/lifecyclenode_client.hpp>

#include "sm_tw/clients/cl_voice/cl_audio_stream_sub.hpp"
#include "sm_tw/orthogonals/or_voice.hpp"

namespace sm_tw
{

void OrVoice::onInitialize()
{
  this->createClient<cl_lifecyclenode::ClLifecycleNode>("/audio");
  this->createClient<cl_voice::ClAudioStreamSub>();
}

}  // namespace sm_tw
