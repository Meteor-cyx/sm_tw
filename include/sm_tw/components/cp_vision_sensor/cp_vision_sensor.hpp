// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

/**
 * @file cp_vision_sensor.hpp
 * @brief 视觉传感器组件 - 统一管理视觉节点的所有话题订阅
 *
 * 此组件挂载在 OrVision 的 ClLifecycleNode 上，负责：
 *   1. 订阅视觉节点发布的所有话题
 *   2. 在回调中将 ROS 消息转换为 SMACC2 一阶事件（primary events）
 *   3. 这些一阶事件不直接触发状态转换，而是供 State Reactor 组合使用
 *
 * 使用方法：
 *   在 OrVision::onInitialize() 中：
 *     auto client = this->createClient<ClLifecycleNode>("vision_node");
 *     client->createComponent<CpVisionSensor>();
 */

#include <smacc2/smacc.hpp>
#include <sm_tw/events/primary_events.hpp>

#include <std_msgs/msg/bool.hpp>
#include <std_msgs/msg/int32.hpp>
#include <std_msgs/msg/string.hpp>
#include <std_msgs/msg/float32.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>

// 视觉节点自定义消息类型
#include <robot_msg/msg/b_box.hpp>
#include <robot_msg/msg/hand_kpt.hpp>
#include <robot_msg/msg/keypoint.hpp>
#include <robot_msg/msg/keypoint_array.hpp>
#include <robot_msg/msg/object.hpp>
#include <robot_msg/msg/object_array.hpp>
#include <robot_msg/msg/person.hpp>
#include <robot_msg/msg/person_array.hpp>

namespace sm_tw::components
{

class CpVisionSensor : public smacc2::ISmaccComponent
{
public:
  // ============================================================
  // 初始化：创建所有话题订阅
  // ============================================================
  void onInitialize() override
  {
    auto node = this->getNode();

    // ----------------------------------------------------------
    // 1. 人脸检测
    // ----------------------------------------------------------
    subFace_ = node->create_subscription<robot_msg::msg::PersonArray>(
      "vision/face_detection"/* TODO: 填写话题名 */, rclcpp::SensorDataQoS(),
      [this](const robot_msg::msg::PersonArray::SharedPtr msg) {
        onFaceDetection(msg);
      });

    // ----------------------------------------------------------
    // 1b. 人脸识别（身份识别）
    // ----------------------------------------------------------
    subFaceIdentity_ = node->create_subscription<std_msgs::msg::String>(
      "face_recognition/identity", rclcpp::SensorDataQoS(),
      [this](const std_msgs::msg::String::SharedPtr msg) {
        onFaceIdentity(msg);
      });

    // ----------------------------------------------------------
    // 2. 人体检测
    // ----------------------------------------------------------
    subBody_ = node->create_subscription<robot_msg::msg::PersonArray>(
      "vision/body_detection"/* TODO: 填写话题名 */, rclcpp::SensorDataQoS(),
      [this](const robot_msg::msg::PersonArray::SharedPtr msg) {
        onBodyDetection(msg);
      });

    // ----------------------------------------------------------
    // 3a. 注视估计 [pitch_deg, yaw_deg, pitch_rad, yaw_rad]
    // ----------------------------------------------------------
    subGazeEstimation_ = node->create_subscription<std_msgs::msg::Float32MultiArray>(
      "gaze/gaze_estimation", rclcpp::SensorDataQoS(),
      [this](const std_msgs::msg::Float32MultiArray::SharedPtr msg) {
        onGazeEstimation(msg);
      });

    // ----------------------------------------------------------
    // 3b. 注视分析 [当前注视次数, 累计注视次数]
    // ----------------------------------------------------------
    subGazeAnalysis_ = node->create_subscription<std_msgs::msg::Float32MultiArray>(
      "gaze/gaze_analysis", rclcpp::SensorDataQoS(),
      [this](const std_msgs::msg::Float32MultiArray::SharedPtr msg) {
        onGazeAnalysis(msg);
      });

    // ----------------------------------------------------------
    // 4. 唇动检测 边沿触发，只在状态跳变的瞬间发一次事件
    // ----------------------------------------------------------
    subLip_ = node->create_subscription<std_msgs::msg::Bool>(
      "lip/lip_analysis", rclcpp::SensorDataQoS(),
      [this](const std_msgs::msg::Bool::SharedPtr msg) {
        onLipDetection(msg);
      });

    // ----------------------------------------------------------
    // 5. 手势检测:按需发布。防抖策略:连续三帧为同一手势
    // ----------------------------------------------------------
    subGesture_ = node->create_subscription<std_msgs::msg::String>(
      "/detection/hand/hand_gesture", rclcpp::SensorDataQoS(),
      [this](const std_msgs::msg::String::SharedPtr msg) {
        onGestureDetection(msg);
      });

    // ----------------------------------------------------------
    // 6. 表情识别 [Anger, Contempt, Disgust, Fear, Happiness, Neutral, Sadness, Surprise]
    // ----------------------------------------------------------
    subEmotion_ = node->create_subscription<std_msgs::msg::Float32MultiArray>(
      "emotion", rclcpp::SensorDataQoS(),
      [this](const std_msgs::msg::Float32MultiArray::SharedPtr msg) {
        onEmotionDetection(msg);
      });

    // ----------------------------------------------------------
    // 7. 姿态检测
    // ----------------------------------------------------------
    subPose_ = node->create_subscription<std_msgs::msg::String>(
      "vision/pose_detection"/* TODO: 填写话题名 */, rclcpp::SensorDataQoS(),
      [this](const std_msgs::msg::String::SharedPtr msg) {
        onPoseDetection(msg);
      });

    // ----------------------------------------------------------
    // x. 预留话题 
    // ----------------------------------------------------------
    // subReserved9_ = node->create_subscription<MsgType>(
    //   ""/* TODO: 填写话题名 */, rclcpp::SensorDataQoS(),
    //   [this](const MsgType::SharedPtr msg) {
    //     onReserved9(msg);
    //   });


    RCLCPP_INFO(getLogger(), "[CpVisionSensor] 已初始化，已创建视觉话题订阅");
  }

private:
  // ============================================================
  // 回调函数：将 ROS 消息转换为一阶事件
  // ============================================================

  void onFaceDetection(const robot_msg::msg::PersonArray::SharedPtr msg)
  {
    int count = static_cast<int>(msg->persons.size());
    if (count > 0)
    {
      auto ev = new events::primary::EvUserFaceDetected(count, true);
      this->postEvent(ev);
    }
  }

  void onBodyDetection(const robot_msg::msg::PersonArray::SharedPtr msg)
  {
    int count = static_cast<int>(msg->persons.size());
    if (count > 0)
    {
      auto ev = new events::primary::EvBodyDetected(count);
      this->postEvent(ev);
    }
  }

  void onGazeEstimation(const std_msgs::msg::Float32MultiArray::SharedPtr msg)
  {
    // 数据格式: [pitch_deg, yaw_deg, pitch_rad, yaw_rad]
    if (msg->data.size() >= 4)
    {
      gaze_pitch_deg_ = msg->data[0];
      gaze_yaw_deg_   = msg->data[1];
      gaze_yaw_rad_   = msg->data[3];
    }
  }

  void onGazeAnalysis(const std_msgs::msg::Float32MultiArray::SharedPtr msg)
  {
    // 数据格式: [当前注视次数, 累计注视次数]
    if (msg->data.size() >= 2)
    {
      int current_count = static_cast<int>(msg->data[0]);
      int total_count   = static_cast<int>(msg->data[1]);

      // 边缘触发：当前注视次数超过阀值时发布一次事件
      if (current_count >= GAZE_FOCUS_THRESHOLD && !gaze_focused_)
      {
        auto ev = new events::primary::EvGazeFocus(static_cast<double>(current_count));
        this->postEvent(ev);
        gaze_focused_ = true;
      }
      else if (current_count < GAZE_FOCUS_THRESHOLD && gaze_focused_)
      {
        // 注视脱离，重置状态
        gaze_focused_ = false;
      }

      // 缓存最新数据供外部查询
      gaze_current_count_ = current_count;
      gaze_total_count_   = total_count;
    }
  }

  void onLipDetection(const std_msgs::msg::Bool::SharedPtr msg)
  {
    bool current = msg->data;

    if (current && !lip_active_)
    {
      // 上升沿：唇动开始
      this->postEvent<events::primary::EvLipMotionStart>();
    }
    else if (!current && lip_active_)
    {
      // 下降沿：唇动停止
      this->postEvent<events::primary::EvLipMotionStop>();
    }

    lip_active_ = current;
  }

  void onGestureDetection(const std_msgs::msg::String::SharedPtr msg)
  {
    const std::string& current = msg->data;

    if (current == gesture_last_type_)
    {
      // 同一手势，累加计数
      gesture_consecutive_count_++;
    }
    else
    {
      // 手势变了，重置计数
      gesture_last_type_ = current;
      gesture_consecutive_count_ = 1;
      gesture_published_ = false;  // 新手势，允许再次发布
    }

    // 达到阀值且未发布过 → 发布一次
    if (gesture_consecutive_count_ >= GESTURE_DEBOUNCE_FRAMES && !gesture_published_)
    {
      auto ev = new events::primary::EvGestureRaw(current, 1.0);
      this->postEvent(ev);
      gesture_published_ = true;  // 同一手势只发布一次
    }
  }

  void onFaceIdentity(const std_msgs::msg::String::SharedPtr msg)
  {
    const std::string& identity = msg->data;

    // 边缘触发：只在身份变化时缓存
    if (identity != face_identity_last_)
    {
      face_identity_last_ = identity;
      RCLCPP_INFO(getLogger(), "[CpVisionSensor] 识别到用户: %s", identity.c_str());
    }
  }

  void onEmotionDetection(const std_msgs::msg::Float32MultiArray::SharedPtr msg)
  {
    // 数据格式: [Anger, Contempt, Disgust, Fear, Happiness, Neutral, Sadness, Surprise]
    static const std::array<std::string, 8> EMOTION_NAMES = {
      "Anger", "Contempt", "Disgust", "Fear",
      "Happiness", "Neutral", "Sadness", "Surprise"
    };

    if (msg->data.size() >= 8)
    {
      // 缓存所有分数
      for (size_t i = 0; i < 8; i++)
      {
        emotion_scores_[i] = msg->data[i];
      }

      // 找出得分最高的情绪
      auto max_it = std::max_element(emotion_scores_.begin(), emotion_scores_.end());
      int max_idx = static_cast<int>(std::distance(emotion_scores_.begin(), max_it));
      const std::string& dominant = EMOTION_NAMES[max_idx];
      float confidence = *max_it;

      // 边缘触发：只在主导情绪变化时才发布事件
      if (dominant != emotion_dominant_last_)
      {
        emotion_dominant_last_ = dominant;
        auto ev = new events::primary::EvUserEmotionRaw(dominant, static_cast<double>(confidence));
        this->postEvent(ev);
      }
    }
  }

  void onPoseDetection(const std_msgs::msg::String::SharedPtr msg)
  {
    auto ev = new events::primary::EvUserPoseRaw(msg->data, 1.0);
    this->postEvent(ev);
  }

  void onTrackingStatus(const std_msgs::msg::Bool::SharedPtr msg)
  {
    if (!msg->data)
    {
      this->postEvent<events::primary::EvVisualTargetLost>();
    }
  }

  // ============================================================
  // 边缘触发 / 防抖状态变量
  // ============================================================
  bool lip_active_ = false;  ///< 唇动状态

  static constexpr int GAZE_FOCUS_THRESHOLD = 10;  ///< 注视确认阀值（连续次数）
  bool gaze_focused_ = false;       ///< 注视状态：用于边缘检测
  float gaze_pitch_deg_ = 0.0f;     ///< 最新俯仰角（度）
  float gaze_yaw_deg_ = 0.0f;       ///< 最新偏航角（度）
  float gaze_yaw_rad_ = 0.0f;       ///< 最新偏航角（弧度）
  int gaze_current_count_ = 0;      ///< 当前注视次数
  int gaze_total_count_ = 0;        ///< 累计注视次数

  static constexpr int GESTURE_DEBOUNCE_FRAMES = 3;  ///< 手势防抖帧数
  std::string gesture_last_type_;        ///< 上一帧手势类型
  int gesture_consecutive_count_ = 0;    ///< 连续相同手势的帧数
  bool gesture_published_ = false;       ///< 当前手势是否已发布过事件

  std::string face_identity_last_;       ///< 上次识别的用户身份

  std::array<float, 8> emotion_scores_{};    ///< 8种情绪分数缓存
  std::string emotion_dominant_last_;        ///< 上次的主导情绪

  // ============================================================
  // 订阅器成员变量
  // ============================================================
  rclcpp::Subscription<robot_msg::msg::PersonArray>::SharedPtr subFace_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr       subFaceIdentity_;
  rclcpp::Subscription<robot_msg::msg::PersonArray>::SharedPtr subBody_;
  rclcpp::Subscription<std_msgs::msg::Float32MultiArray>::SharedPtr subGazeEstimation_;
  rclcpp::Subscription<std_msgs::msg::Float32MultiArray>::SharedPtr subGazeAnalysis_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr         subLip_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr       subGesture_;
  rclcpp::Subscription<std_msgs::msg::Float32MultiArray>::SharedPtr subEmotion_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr       subPose_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr         subTracking_;
};

}  // namespace sm_tw::components
