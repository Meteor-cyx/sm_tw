// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

// ========================================================================================
// DERIVED EVENTS (二阶事件 / 派生事件)
// ========================================================================================
// 这些事件由 State Reactors 通过组合、分析一阶事件产生。
// 它们代表"用户的意图"或"系统应该如何响应"。
//
// 产生方式：
//   - State Reactor：监听多个一阶事件，满足条件时发送二阶事件
//
// 命名规范：
//   - 以 Ev 开头
//   - 唤醒类事件统一前缀 EvWakeBy
// ========================================================================================
#pragma once

#include <smacc2/smacc.hpp>
#include <sr_all_events_go/sr_all_events_go.hpp>
#include <string>

namespace sm_tw::events::derived
{

// ====================================================================================
// 被动唤醒触发事件 (INBOUND TRIGGERS / USER INITIATED)
// ====================================================================================

/// @brief 模糊唤醒词唤醒 - 检测到预设昵称并语义判断为交流意图
/// @details 触发条件：唤醒词模块检测到 "哪吒"/"三太子"/自定义昵称 + 语义确认
struct EvWakeByKeyword : sc::event<EvWakeByKeyword> {};

/// @brief 视听融合唤醒 - 注视 + 唇动 + 语音输入的多模态融合
/// @details 触发条件：EvGazeFocus(>1s) + EvLipMotionStart + 语音输入，语义判断唤醒
struct EvWakeByAVFusion : sc::event<EvWakeByAVFusion> {};

/// @brief 手势/动作唤醒 - 注视 + 预设唤醒手势
/// @details 触发条件：EvGazeFocus(>1s) + EvGestureRaw（系统预设或用户自定义唤醒手势）
struct EvWakeByGesture : sc::event<EvWakeByGesture> {};

/// @brief 长时注视唤醒 - 用户持续注视机器人超过 5 秒
/// @details 触发条件：EvGazeFocus 持续 >5s
struct EvWakeByGaze : sc::event<EvWakeByGaze> {};

/// @brief 触摸唤醒 - 触觉传感器触发且排除自身触碰
/// @details 触发条件：触摸传感器信号 + 非自身触碰判断
struct EvWakeByTouch : sc::event<EvWakeByTouch> {};

/// @brief 物理动觉唤醒 - 检测到用户推/移动机器人（整体或关节）
/// @details 触发条件：IMU/电机位置/电流异常 + 排除障碍碰撞
struct EvWakeByPhysical : sc::event<EvWakeByPhysical> {};

// ====================================================================================
// Wakeup match flow events
// ====================================================================================

/// @brief Local wakeup input stage finished and buffered ASR has been flushed.
/// @details Only used by the normal wakeup branch (`StiWakeupMatch`).
struct EvWakeupMatchFinished : sc::event<EvWakeupMatchFinished> {};

/// @brief Local interrupt input stage finished and buffered ASR has been flushed.
/// @details Only used by the interrupt branch (`StiInterruptMatch`).
struct EvInterruptMatchFinished : sc::event<EvInterruptMatchFinished> {};

/// @brief Current cloud turn reply started signal received from robot_comm action feedback.
struct EvCloudSessionReplyStarted : sc::event<EvCloudSessionReplyStarted> {};

/// @brief Cloud reply audio stream first packet received.
/// @details Legacy event kept for compatibility; StiCloudInference no longer uses raw /audio_stream.
struct EvCloudReplyReceived : sc::event<EvCloudReplyReceived> {};

/// @brief Current cloud turn reply fully finished signal received from robot_comm action result.
struct EvCloudSessionFinished : sc::event<EvCloudSessionFinished> {};

/// @brief Cloud audio playback drain complete signal received from audio_player.
struct EvCloudPlaybackFinished : sc::event<EvCloudPlaybackFinished> {};

/// @brief User requested to interrupt the current interacting flow.
/// @details Emitted by the interacting watcher when a fresh ASR delta arrives with
/// high-confidence face-to-face speaking cues.
struct EvInteractionInterruptRequested : sc::event<EvInteractionInterruptRequested> {};

/// @brief Object tag for the interacting completion state reactor.
struct SrInteractionFinishedTag {};

/// @brief Legacy cloud reply finished event.
/// @details Kept for compatibility; StInteracting no longer uses it as the final exit event.
struct EvCloudReplyFinished : sc::event<EvCloudReplyFinished> {};

/// @brief Interacting completion event emitted by the state reactor after all inputs arrive.
using EvInteractionFinished =
  smacc2::state_reactors::EvAllGo<
  smacc2::state_reactors::SrAllEventsGo,
  SrInteractionFinishedTag>;

/// @brief Session start service call failed (robot_comm unavailable or gRPC error).
struct EvSessionStartFailed : sc::event<EvSessionStartFailed> {};

/// @brief Placeholder boot self-check and any startup-side effects completed successfully.
struct EvBootSelfCheckPassed : sc::event<EvBootSelfCheckPassed> {};

/// @brief Placeholder boot self-check failed.
struct EvBootSelfCheckFailed : sc::event<EvBootSelfCheckFailed> {};

}  // namespace sm_tw::events::derived
