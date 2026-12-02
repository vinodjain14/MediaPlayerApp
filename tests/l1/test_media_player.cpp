#include "media_player.h"

#include <cassert>
#include <iostream>

int main() {
    MediaPlayer player;

    // Initial state
    assert(player.getState() == PlayerState::STOPPED);
    assert(player.getPosition() == 0);

    // Load
    assert(player.load("sample_video.mp4"));
    assert(player.getMediaUrl() == "sample_video.mp4");

    // Play
    assert(player.play());
    assert(player.getState() == PlayerState::PLAYING);

    // Pause
    assert(player.pause());
    assert(player.getState() == PlayerState::PAUSED);

    // Resume
    assert(player.play());
    assert(player.getState() == PlayerState::PLAYING);

    // Forward
    assert(player.forward(30));
    assert(player.getPosition() == 30);

    // Rewind
    assert(player.rewind(10));
    assert(player.getPosition() == 20);

    // Rewind beyond beginning
    assert(player.rewind(30));
    assert(player.getPosition() == 0);

    // Stop
    assert(player.stop());
    assert(player.getState() == PlayerState::STOPPED);
    assert(player.getPosition() == 0);

    std::cout << "All MediaPlayer L1 tests passed"
              << std::endl;

    // load() should reject an empty media URL.
    {
        MediaPlayer player;

        assert(!player.load(""));
        assert(player.getMediaUrl().empty());
        assert(player.getState() == PlayerState::STOPPED);
        assert(player.getPosition() == 0);
    }

    // play() should fail when no media has been loaded.
    {
        MediaPlayer player;

        assert(!player.play());
        assert(player.getState() == PlayerState::STOPPED);
    }

    // pause() should fail when no media has been loaded.
    {
        MediaPlayer player;

        assert(!player.pause());
        assert(player.getState() == PlayerState::STOPPED);
    }

    // pause() should fail when media is loaded but playback has not started.
    {
        MediaPlayer player;

        assert(player.load("sample_video.mp4"));
        assert(!player.pause());
        assert(player.getState() == PlayerState::STOPPED);
    }
    
    // stop() should fail when no media has been loaded.
    {
        MediaPlayer player;

        assert(!player.stop());
        assert(player.getPosition() == 0);
    }

    // forward() should fail when no media has been loaded.
    {
        MediaPlayer player;

        assert(!player.forward(30));
        assert(player.getPosition() == 0);
    }

    // forward() should reject zero and negative durations.
    {
        MediaPlayer player;

        assert(player.load("sample_video.mp4"));

        assert(!player.forward(0));
        assert(!player.forward(-10));

        assert(player.getPosition() == 0);
    }

    // rewind() should fail when no media has been loaded.
    {
        MediaPlayer player;

        assert(!player.rewind(10));
        assert(player.getPosition() == 0);
    }

    // rewind() should reject zero and negative durations.
    {
        MediaPlayer player;

        assert(player.load("sample_video.mp4"));

        assert(!player.rewind(0));
        assert(!player.rewind(-10));

        assert(player.getPosition() == 0);
    }

    return 0;
}
