// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include <lifecyclenode_client/lifecyclenode_client.hpp>

#include "sm_tw/orthogonals/or_voice.hpp"

namespace sm_tw
{

void OrVoice::onInitialize()
{
  this->createClient<cl_lifecyclenode::ClLifecycleNode>("/audio");
}

}  // namespace sm_tw
