// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

// ========================================================================================
// PRIMARY EVENTS (一阶事件 / 原始事件)
// ========================================================================================
// 这些事件直接来自传感器、算法模块或外部系统的原始输出。
// 它们代表"刚刚发生了什么"，而不是"用户的意图是什么"。
//
// 典型用途：
//   - 作为 State Reactors 的输入，组合产生二阶事件
//   - 用于简单的条件判断和状态更新
//   - 作为数据源触发 Client Behaviors
//
// 命名规范：
//   - 以 Ev 开头
//   - 使用过去分词或形容词描述状态（如 Detected, Active, Triggered）
//   - 避免包含业务逻辑语义（如 Wakeup, Confirm）
// ========================================================================================
#pragma once

#include <smacc2/smacc.hpp>
#include <string>

namespace sm_tw::events::primary
{


// ====================================================================================
// 视觉/感知事件 (VISION / PERCEPTION EVENTS)
// 来源：人脸检测、人体检测、姿态估计、注视检测
// ====================================================================================

/// @brief 人脸检测事件 - 在画面中检测到人脸
/// @details 由人脸检测模块触发
struct EvUserFaceDetected : sc::event<EvUserFaceDetected> 
{
    int face_count;           // 检测到的人脸数量
    bool is_frontal;          // 是否正脸
    
    EvUserFaceDetected() : face_count(0), is_frontal(false) {}
    EvUserFaceDetected(int count, bool frontal = false) 
        : face_count(count), is_frontal(frontal) {}
};

/// @brief 人体检测事件 - 检测到人体
/// @details 由人体检测模块触发
struct EvBodyDetected : sc::event<EvBodyDetected> 
{
    int body_count;  // 检测到的人体数量
    
    EvBodyDetected() : body_count(0) {}
    explicit EvBodyDetected(int count) : body_count(count) {}
};

/// @brief 注视焦点事件 - 用户注视方向对准机器人
/// @details 由注视检测模块触发
struct EvGazeFocus : sc::event<EvGazeFocus> 
{
    double duration_ms;  // 注视持续时间（毫秒）
    
    EvGazeFocus() : duration_ms(0.0) {}
    explicit EvGazeFocus(double duration) : duration_ms(duration) {}
};

/// @brief 唇动开始事件 - 检测到唇部运动开始（可能在说话）
struct EvLipMotionStart : sc::event<EvLipMotionStart> {};

/// @brief 唇动停止事件 - 唇部运动停止
struct EvLipMotionStop : sc::event<EvLipMotionStop> {};

/// @brief 手势原始检测事件 - 检测到特定手势
/// @details 如：挥手、点赞、OK 手势等
struct EvGestureRaw : sc::event<EvGestureRaw> 
{
    std::string gesture_type;  // 手势类型标识
    double confidence;         // 识别置信度
    
    EvGestureRaw() : gesture_type(""), confidence(0.0) {}
    EvGestureRaw(const std::string& type, double conf) 
        : gesture_type(type), confidence(conf) {}
};

/// @brief 用户情绪原始检测事件 - 情绪分类结果
/// @details 如：高兴、悲伤、愤怒、惊讶等
struct EvUserEmotionRaw : sc::event<EvUserEmotionRaw> 
{
    std::string emotion;  // 情绪类别
    double confidence;    // 识别置信度
    
    EvUserEmotionRaw() : emotion(""), confidence(0.0) {}
    EvUserEmotionRaw(const std::string& emo, double conf) 
        : emotion(emo), confidence(conf) {}
};

/// @brief 用户姿态原始检测事件 - 姿态/动作分类结果
/// @details 如：站立、坐着、躺着、摔倒等
struct EvUserPoseRaw : sc::event<EvUserPoseRaw> 
{
    std::string pose;     // 姿态类别
    double confidence;    // 识别置信度
    
    EvUserPoseRaw() : pose(""), confidence(0.0) {}
    EvUserPoseRaw(const std::string& p, double conf) 
        : pose(p), confidence(conf) {}
};

/// @brief 视觉目标丢失事件 - 追踪的视觉目标丢失
/// @details 用户离开画面或被遮挡
struct EvVisualTargetLost : sc::event<EvVisualTargetLost> {};


// ====================================================================================
// 定时器事件 (TIMER EVENTS)
// 来源：内部定时器、超时监控
// ====================================================================================

/// @brief 通用超时事件 - 某个操作超时
struct EvTimeout : sc::event<EvTimeout> 
{
    std::string timer_id;  // 定时器标识
    
    EvTimeout() : timer_id("") {}
    explicit EvTimeout(const std::string& id) : timer_id(id) {}
};

/// @brief VAD 窗口期超时事件 - VAD 检测窗口期结束
struct EvVadWindowTimeout : sc::event<EvVadWindowTimeout> {};

/// @brief 边缘匹配超时事件 - 视听匹配窗口期结束
struct EvEdgeMatchingTimeout : sc::event<EvEdgeMatchingTimeout> {};


}  // namespace sm_tw::events::primary
