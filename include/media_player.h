#pragma once

#include <string>

enum class PlayerState {
    STOPPED,
    PLAYING,
    PAUSED
};

class MediaPlayer {
public:
    MediaPlayer();

    // Load a media file or URL.
    bool load(const std::string& mediaUrl);

    // Start or resume playback.
    bool play();

    // Pause playback.
    bool pause();

    // Stop playback and reset position.
    bool stop();

    // Move playback position forward.
    bool forward(int seconds);

    // Move playback position backward.
    bool rewind(int seconds);

    // Simple query APIs used by the application/tests.
    PlayerState getState() const;
    int getPosition() const;
    std::string getMediaUrl() const;

private:
    std::string mediaUrl_;
    PlayerState state_;
    int positionSeconds_;
    bool mediaLoaded_;
};
