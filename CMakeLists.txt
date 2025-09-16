cmake_minimum_required(VERSION 3.14)
project(Unit_Testing_Tut LANGUAGES CXX)

# Global C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------- Main App ----------------
add_executable(my_app src/main.cpp)

# ---------------- Library ----------------
add_library(my_lib 
    src/LibraryCode.cpp
    src/ValidatorCode.cpp
)
target_include_directories(my_lib PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_sources(my_lib PUBLIC
    FILE_SET HEADERS
    BASE_DIRS ${CMAKE_SOURCE_DIR}/src
    FILES
        src/atm_machine.h
        src/bank_server.h
)


# ---------------- GoogleTest ----------------
enable_testing()
add_subdirectory(extern/googletest)

# ---------------- Tests ----------------
add_executable(my_tests 
# tests/test_example.cpp
# tests/first_example.cpp
# tests/coding_assesment.cpp
# tests/gtest_questions.cpp
tests/final_evaluation.cpp)
target_link_libraries(my_tests
    PRIVATE
    my_lib
    GTest::gtest_main
    GTest::gmock
)

include(GoogleTest)
gtest_discover_tests(my_tests)
