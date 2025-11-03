cmake_minimum_required(VERSION 3.14)
project(search_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# nlohmann/json: скачать однофайловую версию json.hpp без подключения подпроекта CMake
set(JSON_INCLUDE_DIR ${CMAKE_BINARY_DIR}/_deps/json/include)
file(MAKE_DIRECTORY ${JSON_INCLUDE_DIR}/nlohmann)
file(DOWNLOAD
  https://raw.githubusercontent.com/nlohmann/json/v3.11.2/single_include/nlohmann/json.hpp
  ${JSON_INCLUDE_DIR}/nlohmann/json.hpp
  STATUS dl_status
  SHOW_PROGRESS
)
list(GET dl_status 0 dl_code)
if(NOT dl_code EQUAL 0)
  message(FATAL_ERROR "Failed to download nlohmann/json.hpp (status: ${dl_status})")
endif()

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
)
set(gtest_disable_pthreads on)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include_directories(${JSON_INCLUDE_DIR})
enable_testing()

add_library(nlohmann_json INTERFACE)
target_include_directories(nlohmann_json INTERFACE ${JSON_INCLUDE_DIR})

add_executable(search_engine
  src/main.cpp
  src/ConverterJSON.cpp
  src/InvertedIndex.cpp
  src/SearchServer.cpp
)

target_include_directories(search_engine PRIVATE include)
target_link_libraries(search_engine PRIVATE nlohmann_json)

add_executable(tests
  tests/tests.cpp
  src/ConverterJSON.cpp
  src/InvertedIndex.cpp
  src/SearchServer.cpp
)
target_include_directories(tests PRIVATE include)
target_link_libraries(tests PRIVATE gtest_main nlohmann_json)

include(GoogleTest)
gtest_discover_tests(tests)