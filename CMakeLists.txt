cmake_minimum_required(VERSION 3.16)
project(carcassonne C)

set(CMAKE_C_STANDARD 11)

# =========================
# Dossiers
# =========================
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_SOURCE_DIR}/include)
set(RAYLIB_PATH ${CMAKE_SOURCE_DIR}/lib/Raylib/windows)

include_directories(${INC_DIR})
include_directories(${RAYLIB_PATH}/include)
link_directories(${RAYLIB_PATH}/lib)

# =========================
# SOURCES PRINCIPALES (sans test_runner)
# =========================
file(GLOB SRC_FILES ${SRC_DIR}/*.c)

list(REMOVE_ITEM SRC_FILES
    ${SRC_DIR}/test_runner.c
)

add_executable(carcassonne ${SRC_FILES})

target_link_libraries(carcassonne
    raylib
    gdi32
    winmm
    opengl32
    dxguid
    ole32
    uuid
    comctl32
)

# =========================
# SOURCES TEST (sans main.c)
# =========================
file(GLOB TEST_FILES ${SRC_DIR}/*.c)

list(REMOVE_ITEM TEST_FILES
    ${SRC_DIR}/main.c
)

add_executable(test_runner ${TEST_FILES})

target_link_libraries(test_runner
    raylib
    gdi32
    winmm
    opengl32
    dxguid
    ole32
    uuid
    comctl32
)

# =========================
# Copy data folder
# =========================
add_custom_command(TARGET carcassonne POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/data
    $<TARGET_FILE_DIR:carcassonne>/data
)

add_custom_command(TARGET test_runner POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/data
    $<TARGET_FILE_DIR:test_runner>/data
)