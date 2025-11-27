/**
 * @file walker_plugin.cpp
 * @author rahulk99
 * @brief Implementation of the Webots walker plugin
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#include "walker/walker_plugin.hpp"
#include <webots/robot.h>
#include <vector>
#include <algorithm>

namespace walker {

void WalkerPlugin::init(webots_ros2_driver::WebotsNode *node,
                       std::unordered_map<std::string, std::string> &parameters) {
  (void)parameters;  // Suppress unused parameter warning
  node_ = node;

  // Get motors
  left_motor_ = wb_robot_get_device("left wheel motor");
  right_motor_ = wb_robot_get_device("right wheel motor");

  // Initialize motors
  wb_motor_set_position(left_motor_, INFINITY);
  wb_motor_set_velocity(left_motor_, 0.0);
  wb_motor_set_position(right_motor_, INFINITY);
  wb_motor_set_velocity(right_motor_, 0.0);

  // Get distance sensors
  // Webots distance sensors are named ds0, ds1, ds_front
  const char* sensor_names[] = {"ds0", "ds1", "ds_front"};
  for (const char* name : sensor_names) {
    WbDeviceTag sensor = wb_robot_get_device(name);
    if (sensor != 0) {
      wb_distance_sensor_enable(sensor, 32);  // Enable with 32ms timestep
      distance_sensors_.push_back(sensor);
    }
  }

  // Create cmd_vel publisher
  cmd_vel_publisher_ = node_->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
}

void WalkerPlugin::step() {
  rclcpp::spin_some(node_->shared_from_this());

  // Read distance sensors
  std::vector<double> distance_readings;
  for (auto sensor : distance_sensors_) {
    double value = wb_distance_sensor_get_value(sensor);
    // Convert to meters (Webots returns values in lookup table range)
    // For our lookup table: 0-0.05m maps to 1020, 0.05-0.15m maps to 0
    double distance = 0.0;
    if (value > 500) {
      // Close range: 0 to 0.05m
      distance = (1020.0 - value) / 1020.0 * 0.05;
    } else {
      // Far range: beyond 0.05m, treat as clear
      distance = 1.0;  // Far enough
    }
    distance_readings.push_back(distance);
  }

  // Update walker with sensor readings
  walker_.updateSensors(distance_readings);

  // Execute walker step
  geometry_msgs::msg::Twist cmd_vel;
  walker_.step(cmd_vel);

  // Publish velocity command
  cmd_vel_publisher_->publish(cmd_vel);

  // Convert Twist to motor commands
  double forward_speed = cmd_vel.linear.x;
  double angular_speed = cmd_vel.angular.z;

  double command_motor_left = (forward_speed - angular_speed * HALF_DISTANCE_BETWEEN_WHEELS) / WHEEL_RADIUS;
  double command_motor_right = (forward_speed + angular_speed * HALF_DISTANCE_BETWEEN_WHEELS) / WHEEL_RADIUS;

  // Set motor velocities
  wb_motor_set_velocity(left_motor_, command_motor_left);
  wb_motor_set_velocity(right_motor_, command_motor_right);
}

}  // namespace walker

#include <pluginlib/class_list_macros.hpp>
PLUGINLIB_EXPORT_CLASS(walker::WalkerPlugin, webots_ros2_driver::PluginInterface)

