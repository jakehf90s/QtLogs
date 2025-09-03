cmake_minimum_required(VERSION 3.16)
project(QLoggerExample)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 components
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Create executable
add_executable(QLoggerExample main.cpp LogsDB.cpp)

# Link Qt6 libraries
target_link_libraries(QLoggerExample 
    Qt6::Core 
    Qt6::Widgets
    Qt6::Sql
)

# Set target properties
set_target_properties(QLoggerExample PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

# Copy logger.h to build directory for include
configure_file(${CMAKE_SOURCE_DIR}/../logger.h ${CMAKE_BINARY_DIR}/logger.h COPYONLY)

# Include directories
target_include_directories(QLoggerExample PRIVATE ${CMAKE_BINARY_DIR})

# Enable MOC
set_target_properties(QLoggerExample PROPERTIES
    AUTOMOC ON
)

