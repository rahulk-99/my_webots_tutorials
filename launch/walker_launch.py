"""
@file walker_launch.py
@author rahulk99
@brief Launch file for the walker node with Webots simulation and rosbag recording
@version 0.1
@date 2025-11-26

@copyright Copyright (c) 2025
Licensed under the Apache License, Version 2.0
"""

import os
import launch
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess, RegisterEventHandler, EmitEvent
from launch.conditions import IfCondition
from launch.event_handlers import OnProcessExit
from launch.events import Shutdown
from launch.substitutions import LaunchConfiguration, PythonExpression
from ament_index_python.packages import get_package_share_directory
from webots_ros2_driver.webots_launcher import WebotsLauncher
from webots_ros2_driver.webots_controller import WebotsController


def generate_launch_description():
    """
    Generate launch description for walker node with Webots and rosbag.

    @return LaunchDescription Launch description
    """
    package_dir = get_package_share_directory('walker')
    robot_description_path = os.path.join(package_dir, 'resource', 'walker_robot.urdf')
    
    # Get source directory for results (so bag files can be committed to git)
    # Use environment variable or find workspace root
    import pathlib
    source_results_dir = None
    
    # Method 1: Check if COLCON_PREFIX_PATH is set (indicates workspace)
    # This is the standard ROS2 workspace environment variable
    colcon_prefix = os.environ.get('COLCON_PREFIX_PATH', '')
    if colcon_prefix:
        # Extract workspace root from prefix path
        # COLCON_PREFIX_PATH is usually: /path/to/workspace/install
        workspace_root = os.path.dirname(colcon_prefix)
        possible_source = os.path.join(workspace_root, 'src', 'walker', 'results')
        if os.path.exists(os.path.join(workspace_root, 'src', 'walker', 'CMakeLists.txt')):
            source_results_dir = possible_source
    
    # Method 2: Try relative to launch file (if running from source)
    # This works when launch file is in the source tree
    if source_results_dir is None:
        launch_file_path = pathlib.Path(__file__)
        possible_source = launch_file_path.parent.parent / 'results'
        if (launch_file_path.parent.parent / 'CMakeLists.txt').exists():
            source_results_dir = str(possible_source)
    
    # Fallback to install directory if source not found
    # This ensures the launch file still works even if source directory can't be found
    if source_results_dir is None:
        source_results_dir = os.path.join(package_dir, 'results')
    
    # Make path absolute
    source_results_dir = os.path.abspath(source_results_dir)

    # Launch argument for enabling/disabling rosbag recording
    record_bag_arg = DeclareLaunchArgument(
        'record_bag',
        default_value='true',
        description='Enable rosbag recording (true/false)'
    )

    # Webots launcher
    webots = WebotsLauncher(
        world=os.path.join(package_dir, 'worlds', 'walker_world.wbt')
    )

    # Webots controller
    webots_controller = WebotsController(
        robot_name='walker_robot',
        parameters=[
            {'robot_description': robot_description_path},
        ]
    )

    # Walker node (optional - plugin handles behavior, but node can be used for monitoring)
    # walker_node = ExecuteProcess(
    #     cmd=['ros2', 'run', 'walker', 'walker_node'],
    #     output='screen'
    # )

    # Create results directory if it doesn't exist (in source directory for git)
    os.makedirs(source_results_dir, exist_ok=True)
    
    # Bag file path with timestamp to avoid conflicts
    # ros2 bag record will create a subdirectory, so we just need a unique base name
    from datetime import datetime
    timestamp = datetime.now().strftime('%Y%m%d_%H%M%S')
    bag_file_path = os.path.abspath(os.path.join(source_results_dir, f'walker_bag_{timestamp}'))
    
    # Debug: Print where bag file will be saved
    print(f"[walker_launch] Results directory: {source_results_dir}")
    print(f"[walker_launch] Bag file will be saved to: {bag_file_path}")

    # Rosbag recording (exclude /camera/* topics)
    # Note: ros2 bag record doesn't support --exclude directly, so we explicitly
    # list topics to record, which naturally excludes /camera/* topics
    rosbag_record = ExecuteProcess(
        cmd=[
            'ros2', 'bag', 'record',
            '-o', bag_file_path,
            # Record all relevant topics except /camera/* topics
            '/cmd_vel',           # Velocity commands
            '/clock',             # Simulation clock
            '/rosout',            # ROS logging
            '/tf',                # Transform tree
            '/tf_static',         # Static transforms
            # Note: /camera/* topics are intentionally excluded to keep bag size manageable
        ],
        output='screen',
        condition=IfCondition(LaunchConfiguration('record_bag'))
    )

    return LaunchDescription([
        record_bag_arg,
        webots,
        webots_controller,
        # walker_node,  # Plugin handles behavior
        rosbag_record,
        RegisterEventHandler(
            event_handler=launch.event_handlers.OnProcessExit(
                target_action=webots,
                on_exit=[launch.actions.EmitEvent(event=launch.events.Shutdown())],
            )
        )
    ])

