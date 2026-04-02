// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
namespace cl_lifecyclenode
{
class ClLifecycleNode;
}

/**
 * @class OrVision
 * @brief 视觉正交域
 *
 * 包含：
 *   - ClLifecycleNode: 管理外部视觉处理节点的生命周期（启停）
 *   - ClStereoCodecManager: 管理双目 hobot_codec 进程启停
 *   - ClStereoJpegBufferPublisher: 双目 JPEG 缓存与 1Hz 发布
 *   - CpVisionSensor:  订阅视觉节点的所有话题，发布一阶事件
 */
namespace sm_tw
{
class OrVision : public smacc2::Orthogonal<OrVision>
{
public:
  void onInitialize() override;
};

}  // namespace sm_tw
