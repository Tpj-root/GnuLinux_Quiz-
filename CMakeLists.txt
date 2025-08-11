cmake_minimum_required(VERSION 3.5)
project(LinuxGnuQuiz LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Path to raylib headers
include_directories(/home/cnc/Desktop/MY_GIT/GnuLinux_Quiz/raylib/include)

add_executable(LinuxGnuQuiz
    main.cpp
)

# Link with raylib static library and required system libs
target_link_libraries(LinuxGnuQuiz
    /home/cnc/Desktop/MY_GIT/GnuLinux_Quiz/raylib/libraylib.a
    m
    pthread
    dl
    rt
    X11
)

# Copy questions.json to build directory
add_custom_command(
    TARGET LinuxGnuQuiz POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/questions.json
        $<TARGET_FILE_DIR:LinuxGnuQuiz>
)