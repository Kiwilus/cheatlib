
cmake_minimum_required(VERSION 3.16)

project(cheatlib
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Source files
file(GLOB_RECURSE CHEATLIB_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# Shared library
add_library(cheatlib SHARED ${CHEATLIB_SOURCES})

# Include directories
target_include_directories(cheatlib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Compiler warnings
if(MSVC)
    target_compile_options(cheatlib PRIVATE /W4)
else()
    target_compile_options(cheatlib PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()

# Library version
set_target_properties(cheatlib PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 0
    OUTPUT_NAME cheatlib
)

# Installation
include(GNUInstallDirs)

install(TARGETS cheatlib
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

message(STATUS "Building cheatlib ${PROJECT_VERSION}")
