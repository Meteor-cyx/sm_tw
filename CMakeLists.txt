cmake_minimum_required(VERSION 3.5)
project(sm_tw)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake_auto REQUIRED)
ament_auto_find_build_dependencies()

find_package(Boost COMPONENTS thread REQUIRED)

ament_auto_add_library(sm_tw_core STATIC
  src/sm_tw/run_sm_tw.cpp
  src/sm_tw/runtime_paths.cpp
  src/sm_tw/sm_tw.cpp
  src/sm_tw/client_behaviors/common/cb_publish_cloud_playback_enabled.cpp
  src/sm_tw/client_behaviors/st_initializing/cb_boot_init_flow.cpp
  src/sm_tw/client_behaviors/st_standby/cb_passive_wake_watcher.cpp
  src/sm_tw/client_behaviors/st_standby/cb_standby_stereo_buffer.cpp
  src/sm_tw/client_behaviors/ss_wakeup/cb_interrupt_collect_match.cpp
  src/sm_tw/client_behaviors/ss_wakeup/cb_wait_cloud_reply_started.cpp
  src/sm_tw/client_behaviors/ss_wakeup/cb_wakeup_match.cpp
  src/sm_tw/client_behaviors/ss_wakeup/cb_wakeup_stereo_publish.cpp
  src/sm_tw/client_behaviors/ss_wakeup/cb_wait_cloud_audio_first_packet.cpp
  src/sm_tw/client_behaviors/st_interacting/cb_interaction_interrupt_watcher.cpp
  src/sm_tw/client_behaviors/st_interacting/cb_wait_cloud_playback_finished.cpp
  src/sm_tw/client_behaviors/st_interacting/cb_wait_cloud_reply_end.cpp
  src/sm_tw/clients/cl_robot_comm/cl_cloud_turn_action_client.cpp
  src/sm_tw/clients/cl_vision/cl_stereo_codec_manager.cpp
  src/sm_tw/clients/cl_vision/cl_stereo_jpeg_buffer_publisher.cpp
  src/sm_tw/orthogonals/or_robot_comm.cpp
  src/sm_tw/orthogonals/or_retrieval.cpp
  src/sm_tw/orthogonals/or_timer.cpp
  src/sm_tw/orthogonals/or_user_manager.cpp
  src/sm_tw/orthogonals/or_vision.cpp
  src/sm_tw/orthogonals/or_voice.cpp
  src/sm_tw/states/st_CriticalFailure.cpp
  src/sm_tw/states/st_DeepSleep.cpp
  src/sm_tw/states/st_EnvironmentBuilding.cpp
  src/sm_tw/states/st_FunctionRestricted.cpp
  src/sm_tw/states/st_Idle.cpp
  src/sm_tw/states/st_Initializing.cpp
  src/sm_tw/states/st_Interacting.cpp
  src/sm_tw/states/st_Maintenance.cpp
  src/sm_tw/states/st_Standby.cpp
  src/sm_tw/states/ss_wakeup_inner_states/sti_cloud_inference.cpp
  src/sm_tw/states/ss_wakeup_inner_states/sti_end_match.cpp
  src/sm_tw/states/ss_wakeup_inner_states/sti_entry_router.cpp
  src/sm_tw/states/ss_wakeup_inner_states/sti_interrupt_match.cpp
  src/sm_tw/states/ss_wakeup_inner_states/sti_wakeup_match.cpp
  src/sm_tw/superstates/ss_wakeup.cpp)

target_include_directories(sm_tw_core
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
set_target_properties(sm_tw_core PROPERTIES
  INTERFACE_INCLUDE_DIRECTORIES
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>;$<INSTALL_INTERFACE:include>")

target_link_libraries(sm_tw_core
  ${Boost_LIBRARIES}
)

ament_auto_add_executable(${PROJECT_NAME}_node
                          src/sm_tw/sm_tw_node.cpp)

target_include_directories(${PROJECT_NAME}_node
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME}_node
  sm_tw_core
)

install(DIRECTORY include/ DESTINATION include)
install(DIRECTORY launch/ DESTINATION share/${PROJECT_NAME}/launch)
install(DIRECTORY config/ DESTINATION share/${PROJECT_NAME}/config)
install(
  TARGETS sm_tw_core
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib)
install(
  TARGETS ${PROJECT_NAME}_node
  RUNTIME DESTINATION lib/${PROJECT_NAME})

ament_export_include_directories(include)
ament_export_libraries(sm_tw_core)
ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)
ament_export_dependencies(
  smacc2
  sr_all_events_go
  cl_ros2_timer
  lifecyclenode_client
  rclcpp_action
  rclcpp
  sensor_msgs
  std_msgs
  geometry_msgs
  robot_msg)

ament_package()
