cmake_minimum_required(VERSION 3.8)
project(raptors_recruitment)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)

#Create the robot distance executable
add_executable(robot_distance src/robot_distance.cpp)

#Link ROS 2 dependencies
ament_target_dependencies(robot_distance
  rclcpp
  geometry_msgs
  nav_msgs
)

#Install executable
install(TARGETS
  robot_distance
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()