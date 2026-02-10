cmake_minimum_required(VERSION 3.8)
project(cpp_node)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)


# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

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

add_executable(simple_node src/simple_node.cpp)
add_executable(publisher_node src/publisher_node.cpp)
add_executable(subscriber_node src/subscriber_node.cpp)
add_executable(landing_service src/landing_service.cpp)
add_executable(landing_client src/landing_client.cpp)

ament_target_dependencies(simple_node rclcpp)
ament_target_dependencies(publisher_node rclcpp std_msgs)
ament_target_dependencies(subscriber_node rclcpp std_msgs std_srvs)
ament_target_dependencies(landing_service rclcpp std_srvs)
ament_target_dependencies(landing_client rclcpp std_srvs)

install(TARGETS
  simple_node
  publisher_node
  subscriber_node
  landing_service
  landing_client
  DESTINATION lib/${PROJECT_NAME}
)



ament_target_dependencies(simple_node rclcpp)
ament_target_dependencies(publisher_node rclcpp std_msgs)


install(TARGETS
  simple_node
  publisher_node
  DESTINATION lib/${PROJECT_NAME}
)


ament_package()
