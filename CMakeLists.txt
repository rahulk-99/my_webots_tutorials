cmake_minimum_required(VERSION 3.8)
project(walker)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(webots_ros2_driver REQUIRED)
find_package(pluginlib REQUIRED)

# Build walker library (for potential unit testing)
# Build as SHARED so it can be linked into the plugin
add_library(walker_lib SHARED
  src/walker.cpp
  src/forward_state.cpp
  src/rotate_state.cpp
)
target_include_directories(walker_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(walker_lib PUBLIC c_std_99 cxx_std_17)
ament_target_dependencies(
  walker_lib
  "rclcpp"
  "geometry_msgs"
  "sensor_msgs"
)

# Build Webots plugin
add_library(walker_plugin SHARED
  src/walker_plugin.cpp
)
target_include_directories(walker_plugin PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(walker_plugin PUBLIC c_std_99 cxx_std_17)
target_link_libraries(walker_plugin walker_lib)
ament_target_dependencies(
  walker_plugin
  "rclcpp"
  "geometry_msgs"
  "webots_ros2_driver"
  "pluginlib"
)

# Build walker node executable
add_executable(walker_node src/walker_node.cpp)
target_include_directories(walker_node PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(walker_node PUBLIC c_std_99 cxx_std_17)
target_link_libraries(walker_node walker_lib)
ament_target_dependencies(
  walker_node
  "rclcpp"
  "geometry_msgs"
  "sensor_msgs"
)

install(TARGETS walker_lib walker_node walker_plugin
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

# Install pluginlib XML file
install(FILES walker_plugin.xml
  DESTINATION share/${PROJECT_NAME}
)

# Export pluginlib plugin description file
pluginlib_export_plugin_description_file(webots_ros2_driver walker_plugin.xml)

# Install launch files
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

# Install world files
install(DIRECTORY worlds
  DESTINATION share/${PROJECT_NAME}
)

# Install resource files
install(DIRECTORY resource
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
