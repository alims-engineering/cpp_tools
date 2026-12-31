# ====================================
# CMakeLists.txt for cpp_tools library
# ====================================

cmake_minimum_required(VERSION 3.28)

project(cpptools
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

message(STATUS "[cpp_tools] TOP LEVEL CMake Loaded")


# ====================================
# Dependencies
# ====================================

include(FetchContent)

set(
    CMAKE_TOOLS_QUIET
    ON
    CACHE BOOL
    "Suppress cmake_tools module loading messages"
)

FetchContent_Declare(
    cmake_tools
    GIT_REPOSITORY https://github.com/alims-engineering/cmake_tools.git
    GIT_TAG main
)

FetchContent_MakeAvailable(cmake_tools)


# ====================================
# Include Core CMake Modules
# ====================================

file(
    GLOB_RECURSE
    CPP_TOOLS_CORE_CMAKE_FILES
    CONFIGURE_DEPENDS

    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/core/*.cmake"
)

foreach(temp_cmake_file IN LISTS CPP_TOOLS_CORE_CMAKE_FILES)

    include("${temp_cmake_file}")

endforeach()


# ====================================
# Generate Aggregate Headers
# ====================================

generate_recursive_directory_aggregate_headers(
    IS_SILENT_MODE
    ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include"
)


# ====================================
# Create Targets
# ====================================

create_targets_recursively_cumulative(
    TARGET_NAME cpp_tools
    TARGET_TYPE STATIC
    SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/src"
    FILE_PATTERNS "*.c" "*.cpp"
)


# ====================================
# Include Directories
# ====================================

get_property(
    CPP_TOOLS_TARGETS
    DIRECTORY
    PROPERTY BUILDSYSTEM_TARGETS
)

foreach(target IN LISTS CPP_TOOLS_TARGETS)

    if(target MATCHES "^cpp_tools.*_static$")

        target_include_directories(
            ${target}
            PUBLIC
                "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        )

    endif()

endforeach()