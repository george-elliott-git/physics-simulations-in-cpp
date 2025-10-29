cmake_minimum_required(VERSION 3.10)
project(BouncingBallOpenGL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Silence GLVND warning
cmake_policy(SET CMP0072 NEW)

# Find OpenGL and GLEW
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)

# Include directories
include_directories(${OPENGL_INCLUDE_DIR} ${GLEW_INCLUDE_DIRS} /usr/include)

# Build executable
add_executable(BouncingBallOpenGL src/main.cpp)

# Link libraries (system-installed glfw)
target_link_libraries(BouncingBallOpenGL ${OPENGL_LIBRARIES} GLEW::GLEW glfw)

