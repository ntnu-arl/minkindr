cmake_minimum_required(VERSION 3.16)
project(minkindr)

find_package(ament_cmake REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(glog REQUIRED)

add_library(minkindr INTERFACE)
target_include_directories(minkindr INTERFACE
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<INSTALL_INTERFACE:include/minkindr>"
)
target_link_libraries(minkindr INTERFACE Eigen3::Eigen glog::glog)
install(DIRECTORY include/ DESTINATION include/minkindr)
install(TARGETS minkindr EXPORT export_minkindr)
ament_export_targets(export_minkindr)
ament_export_dependencies(Eigen3 glog)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(minkindr_tests
    test/test-rotation.cc
    test/test-sim3.cc
    test/test-transformation.cc
    test/test-transformation-2d.cc
  )
  # The empty-vector death test checks an Eigen assertion, even in Release CI.
  target_compile_options(minkindr_tests PRIVATE -UNDEBUG)
  target_link_libraries(minkindr_tests minkindr)
endif()

ament_package()
