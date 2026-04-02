// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
namespace cl_lifecyclenode
{
class ClLifecycleNode;
}

namespace sm_tw
{
class OrVoice : public smacc2::Orthogonal<OrVoice>
{
public:
  void onInitialize() override;
};

}  // namespace sm_tw
