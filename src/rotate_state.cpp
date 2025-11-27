/**
 * @file rotate_state.cpp
 * @author rahulk99
 * @brief Implementation of the RotateState classes
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#include "walker/rotate_state.hpp"
#include "walker/walker.hpp"
#include "walker/forward_state.hpp"

namespace walker {

RotateState::RotateState() {
  rotation_start_time_ = std::chrono::steady_clock::now();
}

bool RotateState::shouldContinueRotating(Walker& walker) const {
  // Check minimum rotation time has passed
  auto elapsed = std::chrono::steady_clock::now() - rotation_start_time_;
  auto elapsed_seconds = std::chrono::duration<double>(elapsed).count();
  
  // Always rotate for minimum time to ensure we move away from obstacle
  if (elapsed_seconds < MIN_ROTATION_TIME) {
    return true;  // Continue rotating for minimum time
  }

  // After minimum time, check if path is clear enough
  // Need to check that sensors show a safe distance, not just "no obstacle"
  const auto& readings = walker.getDistanceReadings();
  if (readings.empty()) {
    return false;  // No sensors, assume clear
  }

  // Check front sensor specifically (usually first or middle sensor)
  // Front sensor must show good clearance
  double front_reading = readings.size() > 0 ? readings[0] : 0.0;
  if (readings.size() >= 3) {
    // If we have 3 sensors, middle one is likely front
    front_reading = readings[2];  // ds_front is typically last in our setup
  } else if (readings.size() >= 2) {
    // Use first sensor as front
    front_reading = readings[0];
  }

  // Front sensor must show clear distance
  if (front_reading > 0.0 && front_reading < CLEAR_DISTANCE) {
    return true;  // Continue rotating, front not clear
  }

  // Also check other sensors - at least one should show good clearance
  bool has_good_clearance = false;
  for (const auto& reading : readings) {
    if (reading > CLEAR_DISTANCE || reading == 0.0) {
      has_good_clearance = true;
      break;
    }
  }

  // Continue rotating if no good clearance found
  return !has_good_clearance;
}

RotateCWState::RotateCWState() : RotateState() {}

std::shared_ptr<WalkerState> RotateCWState::execute(
    Walker& walker, geometry_msgs::msg::Twist& cmd_vel) {
  // Set rotation velocity (clockwise = positive)
  cmd_vel.linear.x = 0.0;
  cmd_vel.linear.y = 0.0;
  cmd_vel.linear.z = 0.0;
  cmd_vel.angular.x = 0.0;
  cmd_vel.angular.y = 0.0;
  cmd_vel.angular.z = ROTATION_SPEED;

  // Check if should transition to Forward
  if (!shouldContinueRotating(walker)) {
    return std::make_shared<ForwardState>();
  }

  // Stay in rotation state
  return nullptr;
}

std::string RotateCWState::getName() const {
  return "RotateCW";
}

RotateCCWState::RotateCCWState() : RotateState() {}

std::shared_ptr<WalkerState> RotateCCWState::execute(
    Walker& walker, geometry_msgs::msg::Twist& cmd_vel) {
  // Set rotation velocity (counterclockwise = negative)
  cmd_vel.linear.x = 0.0;
  cmd_vel.linear.y = 0.0;
  cmd_vel.linear.z = 0.0;
  cmd_vel.angular.x = 0.0;
  cmd_vel.angular.y = 0.0;
  cmd_vel.angular.z = -ROTATION_SPEED;

  // Check if should transition to Forward
  if (!shouldContinueRotating(walker)) {
    return std::make_shared<ForwardState>();
  }

  // Stay in rotation state
  return nullptr;
}

std::string RotateCCWState::getName() const {
  return "RotateCCW";
}

}  // namespace walker

