# Walker Robot Package

## Author
RAHUL KUMAR - rahulk99@umd.edu

## Overview

This package implements a simple walker algorithm similar to a Roomba robot vacuum cleaner. The robot moves forward until it encounters an obstacle (without colliding), then rotates in place until the path ahead is clear. After that, it moves forward again and repeats the process. Each time the robot rotates, it alternates between rotating clockwise and counterclockwise.

The implementation uses the **State Design Pattern** to manage different behaviors (Forward, RotateCW, RotateCCW states).

### Simulation Screenshot

![Walker Robot Simulation](doc/pic.png)

*Walker robot navigating the Webots simulation environment with obstacles and walls.*

## Features

- **State Design Pattern**: Implements walker behavior using Forward, RotateCW, and RotateCCW states
- **Obstacle Avoidance**: Uses distance sensors to detect obstacles
- **Alternating Rotation**: Alternates between clockwise and counterclockwise rotation
- **Webots Integration**: Works with Webots simulation environment
- **ROS2 Bag Recording**: Launch file supports recording bag files (excluding camera topics)

## Dependencies

- **ROS 2 Humble** (or compatible version)
- **webots_ros2_driver**: For Webots-ROS2 integration
- **rclcpp**: ROS2 C++ client library
- **geometry_msgs**: ROS2 geometry messages
- **sensor_msgs**: ROS2 sensor messages
- **pluginlib**: For plugin system

## Build Instructions

1. Navigate to your ROS2 workspace:
   ```bash
   cd ~/ros2_ws
   ```

2. Build the package:
   ```bash
   colcon build --packages-select walker
   ```

3. Source the workspace:
   ```bash
   source install/setup.bash
   ```

## Running the Simulation

### Basic Launch (without bag recording)

```bash
ros2 launch walker walker_launch.py record_bag:=false
```

### Launch with Bag Recording

```bash
ros2 launch walker walker_launch.py record_bag:=true
```

The bag file will be saved to `src/walker/results/walker_bag/` 


## Recording Bag Files

The launch file includes rosbag recording functionality that records all topics **except** `/camera/*` topics to keep file sizes manageable.

### Recording Duration

To record for a specific duration (e.g., 20 seconds), you can manually stop the launch after the desired time, or use:

```bash
timeout 20 ros2 launch walker walker_launch.py
```

### Inspecting Bag Files

After recording, inspect the bag file:

```bash
ros2 bag info src/walker/results/walker_bag/
```

This will show:
- Duration of recording
- Number of messages per topic
- Topic names and types
- Message counts


## Playing Back Bag Files

**Important**: Webots should **NOT** be running when playing back bag files.

1. Stop any running Webots simulations
2. Play back the bag file:

```bash
ros2 bag play src/walker/results/walker_bag/
```

3. In another terminal, you can monitor topics:

```bash
ros2 topic echo /cmd_vel
```

## Package Structure

```
walker/
├── CMakeLists.txt          # Build configuration
├── package.xml             # Package metadata
├── walker_plugin.xml       # Pluginlib plugin description
├── README.md               # This file
├── LICENSE                 # Apache 2.0 license
├── include/
│   └── walker/
│       ├── walker.hpp              # Main walker class
│       ├── walker_state.hpp        # State interface
│       ├── forward_state.hpp        # Forward state
│       ├── rotate_state.hpp         # Rotation states
│       └── walker_plugin.hpp       # Webots plugin
├── src/
│   ├── walker.cpp                  # Walker implementation
│   ├── walker_state.cpp            # State implementations
│   ├── forward_state.cpp           # Forward state implementation
│   ├── rotate_state.cpp            # Rotation states implementation
│   ├── walker_plugin.cpp           # Webots plugin implementation
│   └── walker_node.cpp            # Standalone ROS2 node (optional)
├── launch/
│   └── walker_launch.py           # Launch file
├── worlds/
│   └── walker_world.wbt           # Webots world with obstacles
├── resource/
│   └── walker_robot.urdf          # Robot URDF description
├── doc/
│   ├── pic.png                    # Simulation screenshot
│   ├── UML_Class_Diagram.pdf      # UML class diagram
│   ├── State_Diagram.pdf          # UML state diagram
│   └── Sequence_Diagram.pdf       # UML sequence diagram
└── results/                       # Bag files directory
    └── walker_bag_20251126_231452/  # Recorded bag file (184 KB)
```

## State Design Pattern

The walker algorithm uses the State Design Pattern with three states:

1. **ForwardState**: Robot moves forward until obstacle detected
2. **RotateCWState**: Robot rotates clockwise until path is clear
3. **RotateCCWState**: Robot rotates counterclockwise until path is clear

State transitions:
- Forward → RotateCW/RotateCCW (when obstacle detected, alternates direction)
- RotateCW → Forward (when path is clear)
- RotateCCW → Forward (when path is clear)

## UML Diagrams

### Class Diagram

The following class diagram illustrates the State Design Pattern implementation:

```mermaid
classDiagram
    class Walker {
        -double obstacle_threshold_
        -double forward_speed_
        -vector~double~ distance_readings_
        -shared_ptr~WalkerState~ current_state_
        -bool last_rotation_was_cw_
        +updateSensors(vector~double~)
        +step(Twist&)
        +isObstacleDetected() bool
        +getCurrentStateName() string
    }
    
    class WalkerState {
        <<abstract>>
        +execute(Walker&, Twist&) shared_ptr~WalkerState~
        +getName() string
    }
    
    class ForwardState {
        +execute(Walker&, Twist&) shared_ptr~WalkerState~
        +getName() string
    }
    
    class RotateState {
        #time_point rotation_start_time_
        #double ROTATION_SPEED
        #double MIN_ROTATION_TIME
        #double CLEAR_DISTANCE
        #shouldContinueRotating(Walker&) bool
    }
    
    class RotateCWState {
        +execute(Walker&, Twist&) shared_ptr~WalkerState~
        +getName() string
    }
    
    class RotateCCWState {
        +execute(Walker&, Twist&) shared_ptr~WalkerState~
        +getName() string
    }
    
    class WalkerPlugin {
        -WebotsNode* node_
        -Publisher~Twist~ cmd_vel_publisher_
        -WbDeviceTag left_motor_
        -WbDeviceTag right_motor_
        -vector~WbDeviceTag~ distance_sensors_
        -Walker walker_
        +init(WebotsNode*, parameters)
        +step()
    }
    
    WalkerState <|-- ForwardState
    WalkerState <|-- RotateState
    RotateState <|-- RotateCWState
    RotateState <|-- RotateCCWState
    Walker "1" *-- "1" WalkerState : current_state_
    WalkerPlugin "1" *-- "1" Walker : walker_
```

### State Diagram

The state machine behavior is shown below:

```mermaid
stateDiagram-v2
    [*] --> Forward
    
    state Forward {
        [*] --> Moving
        Moving: Move forward at constant speed
        Moving: Check distance sensors
    }
    
    state RotateCW {
        [*] --> Rotating
        Rotating: Rotate clockwise
        Rotating: Check if path is clear
        Rotating: Ensure min rotation time (3.0s)
    }
    
    state RotateCCW {
        [*] --> Rotating
        Rotating: Rotate counterclockwise
        Rotating: Check if path is clear
        Rotating: Ensure min rotation time (3.0s)
    }
    
    Forward --> RotateCW: Obstacle detected\n(last rotation was CCW)
    Forward --> RotateCCW: Obstacle detected\n(last rotation was CW)
    
    RotateCW --> Forward: Path clear\n(min time elapsed\nand distance > 0.6m)
    RotateCCW --> Forward: Path clear\n(min time elapsed\nand distance > 0.6m)
    
    Forward --> [*]: Stop
```

### Sequence Diagram

The interaction between components during normal operation:

```mermaid
sequenceDiagram
    participant Webots as Webots Simulation
    participant Plugin as WalkerPlugin
    participant Walker as Walker
    participant Forward as ForwardState
    participant Sensors as Distance Sensors
    
    Note over Webots,Sensors: Initialization
    Webots->>Plugin: Initialize plugin
    Plugin->>Walker: Create Walker instance
    Plugin->>Forward: Set initial state
    Plugin->>Sensors: Enable distance sensors
    
    Note over Webots,Sensors: Normal Operation (Forward)
    loop Every simulation step
        Webots->>Plugin: step()
        Plugin->>Sensors: Read distance values
        Sensors-->>Plugin: distance_readings[]
        Plugin->>Walker: updateSensors(distance_readings)
        Plugin->>Walker: step(cmd_vel)
        Walker->>Forward: execute(walker, cmd_vel)
        Forward->>Walker: isObstacleDetected()
        alt Obstacle detected
            Forward->>Walker: Transition to RotateCW
            Walker->>Forward: Create RotateCWState
        else No obstacle
            Forward->>Forward: Set cmd_vel.linear.x
            Forward-->>Walker: Return nullptr (stay in Forward)
        end
        Walker-->>Plugin: cmd_vel
        Plugin->>Webots: Publish /cmd_vel
    end
```

### Detailed UML Diagrams

For more detailed UML diagrams, see the PDF files in the `doc/` directory:
- [`doc/UML_Class_Diagram.pdf`](doc/UML_Class_Diagram.pdf) - Detailed class diagram showing the State Design Pattern structure
- [`doc/State_Diagram.pdf`](doc/State_Diagram.pdf) - Detailed state machine diagram showing state transitions
- [`doc/Sequence_Diagram.pdf`](doc/Sequence_Diagram.pdf) - Detailed sequence diagram showing component interactions

## Testing

The code is structured to support **Level 1 (Unit Testing)** and **Level 2 (Integration Testing)**, though unit tests are not implemented per assignment requirements.

### Level 1 Testing Support
- Individual methods can be tested in isolation (e.g., `isObstacleDetected()`, `updateSensors()`)
- State classes can be tested independently
- Pure functions with clear inputs/outputs

### Level 2 Testing Support
- Component interactions can be tested (Walker ↔ States)
- State machine transitions can be verified
- Sensor integration can be tested
- Library structure (`walker_lib`) allows linking to test executables

### Testability Features
- **Dependency Injection**: Sensor data can be injected via `updateSensors()`
- **Separation of Concerns**: Business logic separated from ROS2 interface
- **Mockable Interfaces**: Abstract `WalkerState` interface allows mocking
- **State Access**: Current state can be queried via `getCurrentStateName()`

## License

This package is licensed under the Apache License 2.0. See LICENSE file for details.


## Assumptions

- ROS 2 Humble is installed and sourced
- Webots R2023b or compatible version
- webots_ros2_driver package is installed
- Workspace is properly set up with colcon

## Troubleshooting

### Plugin not found error

If you see "plugin cannot be found" error:
1. Rebuild the package: `colcon build --packages-select walker`
2. Source the workspace: `source install/setup.bash`
3. Verify plugin XML exists: `ls install/walker/share/walker/walker_plugin.xml`

### Robot not moving

1. Check that Webots simulation is running
2. Verify distance sensors are enabled in the world file
3. Check `/cmd_vel` topic: `ros2 topic echo /cmd_vel`
4. Verify plugin is loaded: Check launch output for errors

