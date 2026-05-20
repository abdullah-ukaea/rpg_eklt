cmake_minimum_required(VERSION 3.16)
project(eklt)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(event_camera_msgs REQUIRED)
find_package(event_camera_codecs REQUIRED)
find_package(OpenCV REQUIRED)
find_package(Ceres REQUIRED)
find_package(gflags REQUIRED)
find_package(glog REQUIRED)

set(HEADERS
  include/error.h
  include/optimizer.h
  include/patch.h
  include/tracker.h
  include/types.h
  include/viewer.h
)

set(SOURCES
  src/optimizer.cpp
  src/tracker.cpp
  src/viewer.cpp
)

add_library(${PROJECT_NAME} ${SOURCES} ${HEADERS})
target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${OpenCV_INCLUDE_DIRS}
)
ament_target_dependencies(${PROJECT_NAME}
  rclcpp
  sensor_msgs
  cv_bridge
  event_camera_msgs
)
target_link_libraries(${PROJECT_NAME}
  ${OpenCV_LIBRARIES}
  Ceres::ceres
  gflags
  glog::glog
  event_camera_codecs::codec
)

add_executable(eklt_node src/eklt_node.cpp)
target_link_libraries(eklt_node ${PROJECT_NAME})
ament_target_dependencies(eklt_node rclcpp)

install(TARGETS
  ${PROJECT_NAME}
  eklt_node
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include
)

install(DIRECTORY config launch
  DESTINATION share/${PROJECT_NAME}
)

ament_export_include_directories(include)
ament_export_libraries(${PROJECT_NAME})
ament_export_dependencies(rclcpp sensor_msgs cv_bridge event_camera_msgs event_camera_codecs)

ament_package()
