/**
 * @file walker_state.hpp
 * @author rahulk99
 * @brief Header file for the Walker State interface (State Design Pattern)
 * @version 0.1
 * @date 2025-11-26
 * 
 * @copyright Copyright (c) 2025
 * Licensed under the Apache License, Version 2.0
 */

#ifndef WALKER_STATE_HPP
#define WALKER_STATE_HPP

#include <geometry_msgs/msg/twist.hpp>
#include <memory>

namespace walker {

/**
 * @brief Forward declaration of Walker class
 */
class Walker;

/**
 * @brief Abstract base class for Walker states (State Design Pattern)
 * 
 * This class defines the interface for all walker states. Each state
 * implements the behavior for a specific phase of the walker algorithm.
 */
class WalkerState {
 public:
  /**
   * @brief Virtual destructor
   */
  virtual ~WalkerState() = default;

  /**
   * @brief Execute the state's behavior
   * 
   * This method is called every simulation step to execute the current
   * state's behavior and determine if a state transition is needed.
   * 
   * @param walker Reference to the Walker context
   * @param cmd_vel Output velocity command to be published
   * @return std::shared_ptr<WalkerState> Next state (or nullptr to stay in current state)
   */
  virtual std::shared_ptr<WalkerState> execute(
      Walker& walker, geometry_msgs::msg::Twist& cmd_vel) = 0;

  /**
   * @brief Get the name of the state (for debugging/logging)
   * 
   * @return std::string State name
   */
  virtual std::string getName() const = 0;
};

}  // namespace walker

#endif  // WALKER_STATE_HPP

