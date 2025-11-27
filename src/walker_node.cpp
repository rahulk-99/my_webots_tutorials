/**
 * @file walker_node.cpp
 * @author rahulk99
 * @brief Implementation of the walker ROS2 node
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#include "walker/walker.hpp"
#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <sensor_msgs/msg/range.hpp>
#include <memory>
#include <vector>

/**
 * @brief WalkerNode class - ROS2 node for the walker algorithm
 * 
 * This node subscribes to distance sensor topics and publishes velocity
 * commands to control the robot's walker behavior.
 */
class WalkerNode : public rclcpp::Node {
 public:
  /**
   * @brief Construct a new WalkerNode object
   */
  WalkerNode()
      : Node("walker_node"),
        walker_(0.3, 0.2) {  // obstacle_threshold=0.3m, forward_speed=0.2m/s
    // Publisher for velocity commands
    cmd_vel_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>(
        "cmd_vel", 10);

    // Subscriber for distance sensors (assuming multiple sensors)
    // In Webots, distance sensors are typically published as sensor_msgs/Range
    distance_sensor_subscriber_ = this->create_subscription<sensor_msgs::msg::Range>(
        "distance_sensor", 10,
        std::bind(&WalkerNode::distanceSensorCallback, this,
                  std::placeholders::_1));

    // Timer to execute walker algorithm at regular intervals
    timer_ = this->create_wall_timer(
        std::chrono::milliseconds(100),  // 10 Hz
        std::bind(&WalkerNode::timerCallback, this));

    RCLCPP_INFO(this->get_logger(), "Walker node started");
  }

 private:
  /**
   * @brief Callback for distance sensor messages
   * 
   * @param msg Range message from distance sensor
   */
  void distanceSensorCallback(const sensor_msgs::msg::Range::SharedPtr msg) {
    // Store the latest reading
    // For multiple sensors, you would maintain a vector and update based on sensor ID
    latest_distance_ = msg->range;
    
    // Update walker with sensor reading
    std::vector<double> readings = {latest_distance_};
    walker_.updateSensors(readings);
  }

  /**
   * @brief Timer callback to execute walker step
   */
  void timerCallback() {
    geometry_msgs::msg::Twist cmd_vel;
    walker_.step(cmd_vel);
    cmd_vel_publisher_->publish(cmd_vel);

    // Log state changes (throttled to avoid spam)
    static std::string last_state = "";
    std::string current_state = walker_.getCurrentStateName();
    if (current_state != last_state) {
      RCLCPP_INFO(this->get_logger(), "State: %s", current_state.c_str());
      last_state = current_state;
    }
  }

  walker::Walker walker_;  ///< Walker algorithm instance
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
  rclcpp::Subscription<sensor_msgs::msg::Range>::SharedPtr distance_sensor_subscriber_;
  rclcpp::TimerBase::SharedPtr timer_;
  double latest_distance_ = 10.0;  ///< Latest distance reading (default to far)
};

/**
 * @brief Main function
 * 
 * @param argc Argument count
 * @param argv Argument vector
 * @return int Exit code
 */
int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<WalkerNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
