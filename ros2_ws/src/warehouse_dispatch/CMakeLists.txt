cmake_minimum_required(VERSION 3.8)
project(warehouse_dispatch)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

# 把主项目的源码引进来
set(CORE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../")
include_directories(${CORE_DIR}/include)

set(CORE_SRC
  ${CORE_DIR}/src/warehouse/domain.cpp
  ${CORE_DIR}/src/dispatch/policy.cpp
  ${CORE_DIR}/src/dispatch/scheduler.cpp
  ${CORE_DIR}/src/audit/trace.cpp
  ${CORE_DIR}/src/app/cli.cpp
)

add_executable(simulator_node src/simulator_node.cpp)
ament_target_dependencies(simulator_node rclcpp std_msgs)

add_executable(dispatcher_node src/dispatcher_node.cpp ${CORE_SRC})
ament_target_dependencies(dispatcher_node rclcpp std_msgs)

install(TARGETS
  simulator_node
  dispatcher_node
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME})

ament_package()
