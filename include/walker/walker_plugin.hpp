/**
 * @file walker_plugin.hpp
 * @author rahulk99
 * @brief Header file for the Webots walker plugin
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#ifndef WALKER_PLUGIN_HPP
#define WALKER_PLUGIN_HPP

#include <webots_ros2_driver/PluginInterface.hpp>
#include <webots_ros2_driver/WebotsNode.hpp>
#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <webots/distance_sensor.h>
#include <webots/motor.h>
#include "walker/walker.hpp"

namespace walker {

/**
 * @brief Webots plugin for the walker robot
 * 
 * This plugin integrates the walker algorithm with Webots simulation.
 * It reads distance sensors and publishes velocity commands.
 */
class WalkerPlugin : public webots_ros2_driver::PluginInterface {
 public:
  /**
   * @brief Initialize the plugin
   * 
   * @param node WebotsNode instance
   * @param parameters Plugin parameters from URDF
   */
  void init(webots_ros2_driver::WebotsNode *node,
            std::unordered_map<std::string, std::string> &parameters) override;

  /**
   * @brief Execute plugin step (called every simulation timestep)
   */
  void step() override;

 private:
  webots_ros2_driver::WebotsNode *node_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
  
  // Webots devices
  WbDeviceTag left_motor_;
  WbDeviceTag right_motor_;
  std::vector<WbDeviceTag> distance_sensors_;
  
  // Walker algorithm
  Walker walker_;
  
  // Constants
  static constexpr double HALF_DISTANCE_BETWEEN_WHEELS = 0.045;
  static constexpr double WHEEL_RADIUS = 0.025;
};

}  // namespace walker

#endif  // WALKER_PLUGIN_HPP

