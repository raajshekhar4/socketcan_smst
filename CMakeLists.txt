cmake_minimum_required(VERSION 3.5)
project(socketcan)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Wall")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Wall")

# CANopenNode (adjust paths if you cloned locally)
include_directories(/usr/local/include)
link_directories(/usr/local/lib)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBNL REQUIRED libnl-3.0 libnl-genl-3.0)

# Include directories for libnl
include_directories(${LIBNL_INCLUDE_DIRS})

# Link directories for libnl
link_directories(${LIBNL_LIBRARY_DIRS})

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

file(GLOB HEADERS "include/*.h")

# Find and link the Serial library
find_package(PkgConfig REQUIRED)
pkg_check_modules(SERIAL REQUIRED libserial)

include_directories(${SERIAL_INCLUDE_DIRS})
include_directories(/usr/include /usr/local/include)
link_directories(/usr/lib /usr/local/lib)



# Include directories containing header files
include_directories(${LIBNL_INCLUDE_DIRS})
link_directories(${LIBNL_LIBRARY_DIRS})
include_directories(socket_can)

# Add the executable
add_executable(socketcan
    src/main.cpp
    src/candev.cpp
    src/canutils.cpp
)



# Include directories containing header files
target_include_directories(socketcan PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Link libnl libraries
target_link_libraries(socketcan ${LIBNL_LIBRARIES})

