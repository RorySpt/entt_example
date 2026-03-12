cmake_minimum_required(VERSION 3.20)
project(entt_example VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Option to use system EnTT, submodule, or fetch it
option(USE_SYSTEM_ENTT "Use system-installed EnTT" OFF)

if(USE_SYSTEM_ENTT)
    find_package(entt CONFIG REQUIRED)
    message(STATUS "Using system EnTT")
elseif(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/external/entt/CMakeLists.txt)
    # Use EnTT submodule
    add_subdirectory(external/entt)
    message(STATUS "Using EnTT submodule")
else()
    # Download EnTT using FetchContent
    include(FetchContent)
    FetchContent_Declare(
        entt
        GIT_REPOSITORY https://github.com/skypjack/entt.git
        GIT_TAG v3.13.1  # Latest stable release as of 2025
    )
    FetchContent_MakeAvailable(entt)
    message(STATUS "Using fetched EnTT (submodule not found)")
endif()

# Add executable
add_executable(entt_example entt_example.cpp)

# Link EnTT
target_link_libraries(entt_example PRIVATE EnTT::EnTT)

# Enable std::format support (may require libc++ with C++20 on some systems)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(entt_example PRIVATE -std=c++20)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 13)
        target_compile_options(entt_example PRIVATE -std=gnu++20)
    endif()
endif()

# For MSVC
if(MSVC)
    target_compile_options(entt_example PRIVATE /std:c++20)
endif()

# Install instructions (optional)
install(TARGETS entt_example DESTINATION bin)