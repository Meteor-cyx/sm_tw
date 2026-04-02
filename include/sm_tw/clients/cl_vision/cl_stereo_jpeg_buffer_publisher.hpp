// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>
#include <sensor_msgs/msg/compressed_image.hpp>

#include <deque>
#include <mutex>
#include <string>

namespace sm_tw::cl_vision
{

class ClStereoJpegBufferPublisher : public smacc2::ISmaccClient
{
public:
  ClStereoJpegBufferPublisher() = default;
  ~ClStereoJpegBufferPublisher() override = default;

  void onInitialize() override;

  // Keep sampling into ring buffer, no output publishing.
  void startBufferingOnly();

  // Burst replay cached frames then start real-time 1Hz publishing.
  void startPublishingWithBurstReplay();

  // Stop real-time publishing while keeping sampling + caching enabled.
  void stopPublishing();

private:
  enum class CameraSide
  {
    Left,
    Right
  };

  struct CameraBuffer
  {
    std::deque<sensor_msgs::msg::CompressedImage> frames;
    rclcpp::Time last_sample_time{0, 0};
    bool sampled_once = false;
  };

  void onLeftImage(const sensor_msgs::msg::CompressedImage::SharedPtr msg);
  void onRightImage(const sensor_msgs::msg::CompressedImage::SharedPtr msg);
  void onImage(const sensor_msgs::msg::CompressedImage::SharedPtr msg, CameraSide side);
  void appendSampleLocked(CameraBuffer & buffer, const sensor_msgs::msg::CompressedImage & msg);
  void replayBufferedImagesBurst();
  void publishFrame(CameraSide side, const sensor_msgs::msg::CompressedImage & msg);

  double sample_hz_ = 1.0;
  int buffer_seconds_ = 5;
  size_t max_buffer_frames_ = 5;
  rclcpp::Duration sample_period_{1, 0};

  std::string left_in_topic_;
  std::string right_in_topic_;
  std::string left_out_topic_;
  std::string right_out_topic_;

  rclcpp::Subscription<sensor_msgs::msg::CompressedImage>::SharedPtr left_sub_;
  rclcpp::Subscription<sensor_msgs::msg::CompressedImage>::SharedPtr right_sub_;
  rclcpp::Publisher<sensor_msgs::msg::CompressedImage>::SharedPtr left_pub_;
  rclcpp::Publisher<sensor_msgs::msg::CompressedImage>::SharedPtr right_pub_;

  CameraBuffer left_buffer_;
  CameraBuffer right_buffer_;

  bool publishing_enabled_ = false;
  std::mutex mutex_;
};

}  // namespace sm_tw::cl_vision
