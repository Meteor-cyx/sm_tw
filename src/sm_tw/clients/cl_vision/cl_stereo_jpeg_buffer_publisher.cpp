// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/clients/cl_vision/cl_stereo_jpeg_buffer_publisher.hpp"

#include <algorithm>
#include <cmath>
#include <functional>

namespace sm_tw::cl_vision
{

void ClStereoJpegBufferPublisher::onInitialize()
{
  auto node = this->getNode();

  sample_hz_ = node->declare_parameter<double>("stereo_jpeg_sample_hz", 1.0);
  if (sample_hz_ <= 0.0)
  {
    RCLCPP_WARN(
      getLogger(), "[ClStereoJpegBufferPublisher] Invalid sample_hz=%.3f, fallback to 1.0",
      sample_hz_);
    sample_hz_ = 1.0;
  }

  buffer_seconds_ = node->declare_parameter<int>("stereo_jpeg_buffer_seconds", 5);
  if (buffer_seconds_ <= 0)
  {
    RCLCPP_WARN(
      getLogger(),
      "[ClStereoJpegBufferPublisher] Invalid buffer_seconds=%d, fallback to 5",
      buffer_seconds_);
    buffer_seconds_ = 5;
  }

  left_in_topic_ = node->declare_parameter<std::string>(
    "stereo_jpeg_left_in_topic", "/camera/left/image_jpeg");
  right_in_topic_ = node->declare_parameter<std::string>(
    "stereo_jpeg_right_in_topic", "/camera/right/image_jpeg");
  left_out_topic_ = node->declare_parameter<std::string>(
    "stereo_jpeg_left_out_topic", "/sm_tw/camera/left/image_jpeg_1hz");
  right_out_topic_ = node->declare_parameter<std::string>(
    "stereo_jpeg_right_out_topic", "/sm_tw/camera/right/image_jpeg_1hz");

  sample_period_ = rclcpp::Duration::from_seconds(1.0 / sample_hz_);
  max_buffer_frames_ =
    std::max<size_t>(1, static_cast<size_t>(std::ceil(sample_hz_ * buffer_seconds_)));

  left_pub_ = node->create_publisher<sensor_msgs::msg::CompressedImage>(left_out_topic_, 10);
  right_pub_ = node->create_publisher<sensor_msgs::msg::CompressedImage>(right_out_topic_, 10);

  left_sub_ = node->create_subscription<sensor_msgs::msg::CompressedImage>(
    left_in_topic_,
    rclcpp::SensorDataQoS(),
    std::bind(&ClStereoJpegBufferPublisher::onLeftImage, this, std::placeholders::_1));
  right_sub_ = node->create_subscription<sensor_msgs::msg::CompressedImage>(
    right_in_topic_,
    rclcpp::SensorDataQoS(),
    std::bind(&ClStereoJpegBufferPublisher::onRightImage, this, std::placeholders::_1));

  RCLCPP_INFO(
    getLogger(),
    "[ClStereoJpegBufferPublisher] Initialized. in=(%s,%s), out=(%s,%s), sample_hz=%.2f, "
    "buffer_seconds=%d, max_frames_per_camera=%zu",
    left_in_topic_.c_str(), right_in_topic_.c_str(),
    left_out_topic_.c_str(), right_out_topic_.c_str(),
    sample_hz_, buffer_seconds_, max_buffer_frames_);
}

void ClStereoJpegBufferPublisher::startBufferingOnly()
{
  std::lock_guard<std::mutex> guard(mutex_);
  publishing_enabled_ = false;
  RCLCPP_INFO(getLogger(), "[ClStereoJpegBufferPublisher] Mode switched to buffer-only");
}

void ClStereoJpegBufferPublisher::startPublishingWithBurstReplay()
{
  replayBufferedImagesBurst();
  {
    std::lock_guard<std::mutex> guard(mutex_);
    publishing_enabled_ = true;
  }
  RCLCPP_INFO(getLogger(), "[ClStereoJpegBufferPublisher] Mode switched to realtime publish");
}

void ClStereoJpegBufferPublisher::stopPublishing()
{
  std::lock_guard<std::mutex> guard(mutex_);
  publishing_enabled_ = false;
  RCLCPP_INFO(getLogger(), "[ClStereoJpegBufferPublisher] Realtime publish stopped");
}

void ClStereoJpegBufferPublisher::onLeftImage(const sensor_msgs::msg::CompressedImage::SharedPtr msg)
{
  onImage(msg, CameraSide::Left);
}

void ClStereoJpegBufferPublisher::onRightImage(const sensor_msgs::msg::CompressedImage::SharedPtr msg)
{
  onImage(msg, CameraSide::Right);
}

void ClStereoJpegBufferPublisher::onImage(
  const sensor_msgs::msg::CompressedImage::SharedPtr msg, CameraSide side)
{
  const auto now = this->getNode()->now();
  bool publish_now = false;
  sensor_msgs::msg::CompressedImage sampled_msg;

  {
    std::lock_guard<std::mutex> guard(mutex_);
    CameraBuffer & buffer = (side == CameraSide::Left) ? left_buffer_ : right_buffer_;
    if (buffer.sampled_once && (now - buffer.last_sample_time) < sample_period_)
    {
      return;
    }

    buffer.sampled_once = true;
    buffer.last_sample_time = now;

    sampled_msg = *msg;
    appendSampleLocked(buffer, sampled_msg);
    publish_now = publishing_enabled_;
  }

  if (publish_now)
  {
    publishFrame(side, sampled_msg);
  }
}

void ClStereoJpegBufferPublisher::appendSampleLocked(
  CameraBuffer & buffer, const sensor_msgs::msg::CompressedImage & msg)
{
  buffer.frames.push_back(msg);
  while (buffer.frames.size() > max_buffer_frames_)
  {
    buffer.frames.pop_front();
  }
}

void ClStereoJpegBufferPublisher::replayBufferedImagesBurst()
{
  std::deque<sensor_msgs::msg::CompressedImage> left_snapshot;
  std::deque<sensor_msgs::msg::CompressedImage> right_snapshot;
  {
    std::lock_guard<std::mutex> guard(mutex_);
    left_snapshot = left_buffer_.frames;
    right_snapshot = right_buffer_.frames;
  }

  const size_t max_count = std::max(left_snapshot.size(), right_snapshot.size());
  for (size_t i = 0; i < max_count; ++i)
  {
    if (i < left_snapshot.size())
    {
      publishFrame(CameraSide::Left, left_snapshot[i]);
    }
    if (i < right_snapshot.size())
    {
      publishFrame(CameraSide::Right, right_snapshot[i]);
    }
  }

  RCLCPP_INFO(
    getLogger(),
    "[ClStereoJpegBufferPublisher] Burst replay finished: left=%zu right=%zu",
    left_snapshot.size(), right_snapshot.size());
}

void ClStereoJpegBufferPublisher::publishFrame(
  CameraSide side, const sensor_msgs::msg::CompressedImage & msg)
{
  if (side == CameraSide::Left)
  {
    if (left_pub_ != nullptr)
    {
      left_pub_->publish(msg);
    }
  }
  else
  {
    if (right_pub_ != nullptr)
    {
      right_pub_->publish(msg);
    }
  }
}

}  // namespace sm_tw::cl_vision
