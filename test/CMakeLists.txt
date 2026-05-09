add_executable(lfsr_test
  ${CMAKE_SOURCE_DIR}/src/lfsr.cpp
  ${CMAKE_SOURCE_DIR}/src/lfsr.hpp

  ${CMAKE_SOURCE_DIR}/test/lfsr_test.cpp
)

target_link_libraries(lfsr_test PRIVATE GTest::gtest GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(lfsr_test)
