/**
 * @file walker.hpp
 * @author rahulk99
 * @brief Header file for the Walker class - main walker algorithm implementation
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#ifndef WALKER_HPP
#define WALKER_HPP

#include "walker/walker_state.hpp"
#include <memory>
#include <vector>

namespace walker {

/**
 * @brief Walker class implementing the Roomba-like walker algorithm
 * 
 * This class implements a simple walker algorithm that:
 * 1. Moves forward until obstacle detected
 * 2. Rotates in place (alternating direction) until path is clear
 * 3. Repeats the process
 * 
 * Uses the State design pattern to manage different behaviors.
 * 
 * @note This class is designed to support Level 1 (unit) and Level 2 (integration) testing:
 * - Level 1: Individual methods (isObstacleDetected(), updateSensors(), etc.) can be tested in isolation
 * - Level 2: State machine behavior and component interactions can be tested together
 * - Sensor data can be injected via updateSensors() for testing
 * - State can be queried via getCurrentStateName() for verification
 */
class Walker {
 public:
  /**
   * @brief Construct a new Walker object
   * 
   * @param obstacle_threshold Distance threshold for obstacle detection (meters)
   * @param forward_speed Forward movement speed (m/s)
   */
  Walker(double obstacle_threshold = 0.3, double forward_speed = 0.2);

  /**
   * @brief Destroy the Walker object
   */
  ~Walker() = default;

  /**
   * @brief Update the walker with current sensor readings
   * 
   * @param distance_readings Vector of distance sensor readings (meters)
   */
  void updateSensors(const std::vector<double>& distance_readings);

  /**
   * @brief Execute one step of the walker algorithm
   * 
   * @param cmd_vel Output velocity command
   */
  void step(geometry_msgs::msg::Twist& cmd_vel);

  /**
   * @brief Check if an obstacle is detected
   * 
   * @return true if obstacle detected
   * @return false if path is clear
   */
  bool isObstacleDetected() const;

  /**
   * @brief Get the current state name (for debugging)
   * 
   * @return std::string Current state name
   */
  std::string getCurrentStateName() const;

  /**
   * @brief Get obstacle threshold
   * 
   * @return double Obstacle threshold in meters
   */
  double getObstacleThreshold() const { return obstacle_threshold_; }

  /**
   * @brief Get forward speed
   * 
   * @return double Forward speed in m/s
   */
  double getForwardSpeed() const { return forward_speed_; }

  /**
   * @brief Get current distance sensor readings
   * 
   * @return const std::vector<double>& Reference to distance readings
   */
  const std::vector<double>& getDistanceReadings() const { return distance_readings_; }

  // Friend classes for state access
  friend class ForwardState;
  friend class RotateState;
  friend class RotateCWState;
  friend class RotateCCWState;

 private:
  double obstacle_threshold_;  ///< Distance threshold for obstacle detection
  double forward_speed_;       ///< Forward movement speed
  std::vector<double> distance_readings_;  ///< Current distance sensor readings
  std::shared_ptr<WalkerState> current_state_;  ///< Current state
  bool last_rotation_was_cw_;  ///< Track rotation direction for alternation
};

}  // namespace walker

#endif  // WALKER_HPP

