cmake_minimum_required(VERSION 3.14)

project(calculator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
mathlib
GIT_REPOSITORY https://github.com/Dominika-Politova/mathlib_repo.git
GIT_TAG main
)
FetchContent_MakeAvailable(mathlib)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP ON
)
FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.12.0
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(spdlog)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(googletest)

add_library(calculator_lib src/application.cpp src/logger.cpp)

target_include_directories(calculator_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(calculator_lib PRIVATE 
mathlib 
nlohmann_json::nlohmann_json
spdlog::spdlog
)

add_executable(calculator src/main.cpp)

target_link_libraries(calculator PRIVATE calculator_lib)

install(TARGETS calculator DESTINATION bin)

enable_testing()

add_executable(run_tests tests/test_application.cpp)

target_link_libraries(run_tests PRIVATE calculator_lib GTest::gtest_main nlohmann_json::nlohmann_json)

include(GoogleTest)
gtest_discover_tests(run_tests)

find_program(CLANG_FORMAT_BIN clang-format)
if(CLANG_FORMAT_BIN)
file(GLOB_RECURSE ALL_SOURCE_FILES 
src/*.cpp 
src/*.hpp
include/*.cpp 
include/*.hpp  
mathlib/include/*.h)

add_custom_target(format COMMAND ${CLANG_FORMAT_BIN} -i ${ALL_SOURCE_FILES} COMMENT "Running clang-format")
endif()

find_program(CLANG_TIDY_BIN clang-tidy)
if(CLANG_TIDY_BIN)
file(GLOB_RECURSE ALL_CPP_FILES src/*.cpp)
add_custom_target(tidy COMMAND ${CLANG_TIDY_BIN} -p ${CMAKE_BINARY_DIR} ${ALL_CPP_FILES} COMMENT "Running clang-tidy")
endif()
