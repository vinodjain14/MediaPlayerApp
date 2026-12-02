# MediaPlayerApp

Simple C++ media player application with L1 tests.

## Current APIs

- load()
- play()
- pause()
- stop()
- forward()
- rewind()
- getState()
- getPosition()
- getMediaUrl()

## Future APIs

- seek()
- getPositionUpdates()
- setRate()

## Build

cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

cmake --build build -j2

## Run

./build/media_player_app

## Run L1 Tests

ctest --test-dir build --output-on-failure
