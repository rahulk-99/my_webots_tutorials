/**
 * @file forward_state.hpp
 * @author rahulk99
 * @brief Header file for the Forward state of the walker
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#ifndef FORWARD_STATE_HPP
#define FORWARD_STATE_HPP

#include "walker/walker_state.hpp"

namespace walker {

/**
 * @brief Forward state - robot moves forward until obstacle detected
 * 
 * This state implements the forward movement behavior. The robot moves
 * straight ahead at a constant speed until an obstacle is detected by
 * the distance sensors.
 */
class ForwardState : public WalkerState {
 public:
  /**
   * @brief Construct a new ForwardState object
   */
  ForwardState();

  /**
   * @brief Execute forward movement
   * 
   * Moves the robot forward. Transitions to rotation state if obstacle detected.
   * 
   * @param walker Reference to the Walker context
   * @param cmd_vel Output velocity command
   * @return std::shared_ptr<WalkerState> Next state (RotateCW or RotateCCW) or nullptr
   */
  std::shared_ptr<WalkerState> execute(
      Walker& walker, geometry_msgs::msg::Twist& cmd_vel) override;

  /**
   * @brief Get the state name
   * 
   * @return std::string "Forward"
   */
  std::string getName() const override;
};

}  // namespace walker

#endif  // FORWARD_STATE_HPP

