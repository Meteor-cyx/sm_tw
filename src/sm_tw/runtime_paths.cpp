// Copyright 2024 Your Organization
// Licensed under the Apache License, Version 2.0

#include "sm_tw/runtime_paths.hpp"

namespace sm_tw
{

std::filesystem::path findRepoRoot()
{
  namespace fs = std::filesystem;
  std::error_code ec;

  auto current = fs::current_path(ec);
  if (!ec)
  {
    for (auto probe = current; !probe.empty(); probe = probe.parent_path())
    {
      if (fs::exists(probe / "colcon_defaults.yaml", ec) && fs::exists(probe / "src", ec))
      {
        return probe;
      }
      if (fs::exists(probe / ".git", ec))
      {
        return probe;
      }
      if (probe == probe.root_path())
      {
        break;
      }
    }
  }

  auto executable = fs::read_symlink("/proc/self/exe", ec);
  if (!ec)
  {
    if (executable.is_relative())
    {
      executable = fs::absolute(executable, ec);
    }

    for (auto probe = executable.parent_path(); !probe.empty(); probe = probe.parent_path())
    {
      if (fs::exists(probe / "colcon_defaults.yaml", ec) && fs::exists(probe / "src", ec))
      {
        return probe;
      }
      if (fs::exists(probe / ".git", ec))
      {
        return probe;
      }
      if (probe == probe.root_path())
      {
        break;
      }
    }
  }

  return current;
}

}  // namespace sm_tw
