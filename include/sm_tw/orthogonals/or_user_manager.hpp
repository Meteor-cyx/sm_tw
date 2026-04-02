#pragma once

#include <smacc2/smacc.hpp>

namespace sm_tw
{

// ==============================================================
// 核心状态管理正交区
// 管理所有与外部真实世界人类交互产生的信息，聚合在一张大表里
// ==============================================================
class OrUserManager : public smacc2::Orthogonal<OrUserManager>
{
public:
  void onInitialize() override;
};

} // namespace sm_tw
