// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

// ========================================================================================
// EVENTS UNIFIED HEADER (事件统一入口)
// ========================================================================================
// 此文件是所有事件的统一入口，提供便捷的 namespace 别名。
//
// 使用方法：
//   #include "events/events.hpp"
//
//   // 使用一阶事件
//   postEvent<ev1::EvVoiceActivityDetected>();
//
//   // 使用二阶事件
//   postEvent<ev2::EvAuthenticWakeup>();
//
// 事件层级说明：
//   ┌─────────────────────────────────────────────────────────────────┐
//   │  一阶事件 (Primary Events)                                       │
//   │  - 直接来自传感器/算法的原始输出                                   │
//   │  - 命名空间: sm_tw::events::primary (别名: ev1)                   │
//   │  - 示例: EvVoiceActivityDetected, EvUserFaceDetected             │
//   └─────────────────────────────────────────────────────────────────┘
//                               │
//                               ▼  State Reactors / Client Behaviors
//   ┌─────────────────────────────────────────────────────────────────┐
//   │  二阶事件 (Derived Events)                                       │
//   │  - 由逻辑组合/推导产生的高层语义事件                               │
//   │  - 命名空间: sm_tw::events::derived (别名: ev2)                   │
//   │  - 示例: EvAuthenticWakeup, EvUserDistress                       │
//   └─────────────────────────────────────────────────────────────────┘
//                               │
//                               ▼  触发状态转换
//   ┌─────────────────────────────────────────────────────────────────┐
//   │  状态机状态转换                                                   │
//   │  StStandby → SsWakeup → StInteracting → ...                      │
//   └─────────────────────────────────────────────────────────────────┘
//
// ========================================================================================
#pragma once

// 一阶事件：传感器/算法原始输出
#include "primary_events.hpp"

// 二阶事件：逻辑推导/融合决策结果
#include "derived_events.hpp"


namespace sm_tw
{

// ====================================================================================
// 便捷命名空间别名 (Namespace Aliases)
// ====================================================================================
// 使用短别名简化代码，同时保持语义清晰

/// @brief ev1 - 一阶事件别名
/// @details 使用示例: ev1::EvVoiceActivityDetected
namespace ev1 = events::primary;

/// @brief ev2 - 二阶事件别名
/// @details 使用示例: ev2::EvAuthenticWakeup
namespace ev2 = events::derived;
}  // namespace sm_tw
