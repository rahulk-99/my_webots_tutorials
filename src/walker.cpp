/**
 * @file walker.cpp
 * @author rahulk99
 * @brief Implementation of the Walker class
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#include "walker/walker.hpp"
#include "walker/forward_state.hpp"
#include "walker/rotate_state.hpp"
#include <algorithm>

namespace walker {

Walker::Walker(double obstacle_threshold, double forward_speed)
    : obstacle_threshold_(obstacle_threshold),
      forward_speed_(forward_speed),
      last_rotation_was_cw_(false) {
  // Initialize to Forward state
  current_state_ = std::make_shared<ForwardState>();
}

void Walker::updateSensors(const std::vector<double>& distance_readings) {
  distance_readings_ = distance_readings;
}

void Walker::step(geometry_msgs::msg::Twist& cmd_vel) {
  // Execute current state and check for state transition
  auto next_state = current_state_->execute(*this, cmd_vel);
  
  if (next_state != nullptr) {
    current_state_ = next_state;
    // Re-execute with new state to get correct velocity command
    current_state_->execute(*this, cmd_vel);
  }
}

bool Walker::isObstacleDetected() const {
  if (distance_readings_.empty()) {
    return false;
  }
  
  // Check if any sensor reading is below threshold
  for (const auto& reading : distance_readings_) {
    if (reading < obstacle_threshold_ && reading > 0.0) {
      return true;
    }
  }
  return false;
}

std::string Walker::getCurrentStateName() const {
  return current_state_->getName();
}

}  // namespace walker

