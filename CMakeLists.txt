# CMakeLists.txt for the cpptools library.
# Location: C:\..\libs\cpptools\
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
#   include<lib> 
# ====================================
include(FetchContent)


set(CMAKE_TOOLS_QUIET ON CACHE BOOL "Suppress cmake_tools module loading messages")
#add_subdirectory("C:/Alims/engineering/cmake_tools"	${CMAKE_BINARY_DIR}/cmake_tools)
FetchContent_Declare(   cmake_tools     GIT_REPOSITORY https://github.com/alims-engineering/cmake_tools.git     GIT_TAG main)
FetchContent_MakeAvailable(cmake_tools)


# ============================================
#  include ${git_repo}/cmake files
# ============================================

file(
    GLOB_RECURSE
    CPP_TOOLS_CORE_CMAKE_FILES
    CONFIGURE_DEPENDS

    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/core/*.cmake"
)

foreach(temp_cmake_file IN LISTS CPP_TOOLS_CORE_CMAKE_FILES)

    include("${temp_cmake_file}")

endforeach()

generate_recursive_directory_aggregate_headers(
    IS_SILENT_MODE
    ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

create_targets_recursively_cumulative(
    TARGET_NAME cpp_tools
    TARGET_TYPE STATIC #INTERFACE
    SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/src"
    FILE_PATTERNS "*.c" "*.cpp"
)

target_include_directories(cpp_tools_static PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include" )