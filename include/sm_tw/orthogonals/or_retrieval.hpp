// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{

class OrRetrieval : public smacc2::Orthogonal<OrRetrieval>
{
public:
  void onInitialize() override;
};

}  // namespace sm_tw
