#!/usr/bin/env python3
import os
from datetime import datetime
from pathlib import Path

from launch import LaunchDescription
from launch_ros.actions import Node


def _find_repo_root() -> Path:
    current = Path(__file__).resolve()
    git_fallback = None
    for parent in [current.parent, *current.parents]:
        if (parent / "colcon_defaults.yaml").exists() and (parent / "src").is_dir():
            return parent
        if (parent / ".git").exists():
            git_fallback = parent
    return git_fallback if git_fallback else Path.cwd()


def _prepare_runtime_log_env() -> dict:
    log_root = os.environ.get("TANGWEN_LOG_ROOT")
    if not log_root:
        log_root = str(_find_repo_root() / "runtime_logs")

    session = os.environ.get("TANGWEN_LOG_SESSION")
    if not session:
        session = datetime.now().strftime("%Y%m%d_%H%M%S")

    ros_log_dir = Path(log_root) / session / "sm_tw" / "ros"
    ros_log_dir.mkdir(parents=True, exist_ok=True)

    return {
        "TANGWEN_LOG_ROOT": str(log_root),
        "TANGWEN_LOG_SESSION": session,
        "ROS_LOG_DIR": str(ros_log_dir),
    }


def generate_launch_description():
    log_env = _prepare_runtime_log_env()
    return LaunchDescription([
        Node(
            package='sm_tw',
            executable='sm_tw_node',
            name='sm_tw_node',
            output='screen',
            additional_env=log_env
        )
    ])
