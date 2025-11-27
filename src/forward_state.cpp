/**
 * @file forward_state.cpp
 * @author rahulk99
 * @brief Implementation of the ForwardState class
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#include "walker/forward_state.hpp"
#include "walker/walker.hpp"
#include "walker/rotate_state.hpp"

namespace walker {

ForwardState::ForwardState() = default;

std::shared_ptr<WalkerState> ForwardState::execute(
    Walker& walker, geometry_msgs::msg::Twist& cmd_vel) {
  // Set forward velocity
  cmd_vel.linear.x = walker.getForwardSpeed();
  cmd_vel.linear.y = 0.0;
  cmd_vel.linear.z = 0.0;
  cmd_vel.angular.x = 0.0;
  cmd_vel.angular.y = 0.0;
  cmd_vel.angular.z = 0.0;

  // Check for obstacle
  if (walker.isObstacleDetected()) {
    // Transition to rotation state, alternating direction
    if (walker.last_rotation_was_cw_) {
      walker.last_rotation_was_cw_ = false;
      return std::make_shared<RotateCCWState>();
    } else {
      walker.last_rotation_was_cw_ = true;
      return std::make_shared<RotateCWState>();
    }
  }

  // Stay in forward state
  return nullptr;
}

std::string ForwardState::getName() const {
  return "Forward";
}

}  // namespace walker

