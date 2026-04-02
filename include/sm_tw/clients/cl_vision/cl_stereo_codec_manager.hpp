// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0
#pragma once

#include <smacc2/smacc.hpp>

#include <mutex>
#include <string>
#include <sys/types.h>

namespace sm_tw::cl_vision
{

class ClStereoCodecManager : public smacc2::ISmaccClient
{
public:
  ClStereoCodecManager() = default;
  ~ClStereoCodecManager() override;

  void onInitialize() override;

  // Ensure left/right codec instances are both running.
  bool ensureStarted();

  // Stop left/right codec instances launched by this client.
  void stopAll();

  // Returns true when both left/right codec processes are alive.
  bool isRunning();

private:
  struct ProcessInfo
  {
    pid_t pid = -1;
    std::string node_name;
    std::string input_topic;
    std::string output_topic;
  };

  bool ensureStartedLocked();
  bool launchProcess(ProcessInfo & proc);
  void stopProcess(ProcessInfo & proc);
  bool stopProcessWithSignal(ProcessInfo & proc, int signal_value, int wait_ms);
  void refreshProcessState(ProcessInfo & proc);

  ProcessInfo left_process_;
  ProcessInfo right_process_;
  std::string codec_in_mode_;
  std::string codec_in_format_;
  std::string codec_out_mode_;
  std::string codec_out_format_;
  std::string codec_log_level_;
  std::mutex mutex_;
};

}  // namespace sm_tw::cl_vision
