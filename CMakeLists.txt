cmake_minimum_required(VERSION 3.16)

project(MediaPlayerApp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------------------------------------------------
# MediaPlayer library
# ------------------------------------------------------------

add_library(
    media_player
    STATIC
    src/media_player.cpp
)

target_include_directories(
    media_player
    PUBLIC
    include
)

# ------------------------------------------------------------
# Demo application
# ------------------------------------------------------------

add_executable(
    media_player_app
    app/main.cpp
)

target_link_libraries(
    media_player_app
    PRIVATE
    media_player
)

# ------------------------------------------------------------
# Tests
# ------------------------------------------------------------

enable_testing()

add_executable(
    test_media_player
    tests/l1/test_media_player.cpp
)

target_link_libraries(
    test_media_player
    PRIVATE
    media_player
)

add_test(
    NAME MediaPlayerL1Tests
    COMMAND test_media_player
)
