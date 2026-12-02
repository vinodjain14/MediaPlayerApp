cmake_minimum_required(VERSION 3.16)

project(MediaPlayerApp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------------------------------------------------
# GCC code coverage is always enabled
# ------------------------------------------------------------

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")

    message(STATUS "GCC coverage instrumentation enabled")

    add_compile_options(
        --coverage
        -O0
        -g
    )

    add_link_options(
        --coverage
    )

endif()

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
# L1 tests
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

# ------------------------------------------------------------
# Coverage report
# ------------------------------------------------------------

find_program(LCOV_EXECUTABLE lcov)
find_program(GENHTML_EXECUTABLE genhtml)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU"
   AND LCOV_EXECUTABLE
   AND GENHTML_EXECUTABLE)

    add_custom_target(
        coverage

        # Remove old execution counters so every report is fresh.
        COMMAND ${LCOV_EXECUTABLE}
                --zerocounters
                --directory ${CMAKE_BINARY_DIR}

        # Run L1 tests.
        COMMAND ${CMAKE_CTEST_COMMAND}
                --output-on-failure

        # Capture coverage.
        COMMAND ${LCOV_EXECUTABLE}
                --capture
                --directory ${CMAKE_BINARY_DIR}
                --output-file ${CMAKE_BINARY_DIR}/coverage.info

	# Keep only production source files from this repository.
	COMMAND ${LCOV_EXECUTABLE}
        	--extract
        	${CMAKE_BINARY_DIR}/coverage.info
        	"${CMAKE_SOURCE_DIR}/src/*"
        	--output-file
        	${CMAKE_BINARY_DIR}/coverage-filtered.info

	# Delete the previous HTML report so stale files cannot remain.
	COMMAND ${CMAKE_COMMAND}
        	-E remove_directory
	        ${CMAKE_BINARY_DIR}/coverage-html

        # Generate browser-readable LCOV HTML.
        COMMAND ${GENHTML_EXECUTABLE}
                ${CMAKE_BINARY_DIR}/coverage-filtered.info
                --output-directory
                ${CMAKE_BINARY_DIR}/coverage-html

        DEPENDS test_media_player

        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}

        COMMENT "Running L1 tests and generating coverage report"
    )

endif()
