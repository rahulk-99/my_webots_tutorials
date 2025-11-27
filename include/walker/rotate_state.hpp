/**
 * @file rotate_state.hpp
 * @author rahulk99
 * @brief Header file for the Rotate states (clockwise and counterclockwise)
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#ifndef ROTATE_STATE_HPP
#define ROTATE_STATE_HPP

#include "walker/walker_state.hpp"
#include <chrono>

namespace walker {

/**
 * @brief Base class for rotation states
 * 
 * Provides common functionality for both clockwise and counterclockwise rotation.
 */
class RotateState : public WalkerState {
 protected:
  std::chrono::steady_clock::time_point rotation_start_time_;
  static constexpr double ROTATION_SPEED = 0.5;  // rad/s
  static constexpr double MIN_ROTATION_TIME = 3.0;  // seconds - rotate for at least 3 seconds to clear obstacle
  static constexpr double CLEAR_DISTANCE = 0.6;  // meters - minimum distance to consider path clear (increased)

 public:
  /**
   * @brief Construct a new RotateState object
   */
  RotateState();

  /**
   * @brief Check if rotation should continue
   * 
   * @param walker Reference to the Walker context
   * @return true if should continue rotating
   * @return false if path is clear and should transition to Forward
   */
  bool shouldContinueRotating(Walker& walker) const;
};

/**
 * @brief Rotate clockwise state
 * 
 * Rotates the robot clockwise (positive angular velocity) until path is clear.
 */
class RotateCWState : public RotateState {
 public:
  /**
   * @brief Construct a new RotateCWState object
   */
  RotateCWState();

  /**
   * @brief Execute clockwise rotation
   * 
   * @param walker Reference to the Walker context
   * @param cmd_vel Output velocity command
   * @return std::shared_ptr<WalkerState> Next state (Forward) or nullptr
   */
  std::shared_ptr<WalkerState> execute(
      Walker& walker, geometry_msgs::msg::Twist& cmd_vel) override;

  /**
   * @brief Get the state name
   * 
   * @return std::string "RotateCW"
   */
  std::string getName() const override;
};

/**
 * @brief Rotate counterclockwise state
 * 
 * Rotates the robot counterclockwise (negative angular velocity) until path is clear.
 */
class RotateCCWState : public RotateState {
 public:
  /**
   * @brief Construct a new RotateCCWState object
   */
  RotateCCWState();

  /**
   * @brief Execute counterclockwise rotation
   * 
   * @param walker Reference to the Walker context
   * @param cmd_vel Output velocity command
   * @return std::shared_ptr<WalkerState> Next state (Forward) or nullptr
   */
  std::shared_ptr<WalkerState> execute(
      Walker& walker, geometry_msgs::msg::Twist& cmd_vel) override;

  /**
   * @brief Get the state name
   * 
   * @return std::string "RotateCCW"
   */
  std::string getName() const override;
};

}  // namespace walker

#endif  // ROTATE_STATE_HPP

