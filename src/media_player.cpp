#include "media_player.h"

MediaPlayer::MediaPlayer()
    : state_(PlayerState::STOPPED),
      positionSeconds_(0),
      mediaLoaded_(false) {
}

bool MediaPlayer::load(const std::string& mediaUrl) {
    if (mediaUrl.empty()) {
        return false;
    }

    mediaUrl_ = mediaUrl;
    positionSeconds_ = 0;
    state_ = PlayerState::STOPPED;
    mediaLoaded_ = true;

    return true;
}

bool MediaPlayer::play() {
    if (!mediaLoaded_) {
        return false;
    }

    state_ = PlayerState::PLAYING;
    return true;
}

bool MediaPlayer::pause() {
    if (!mediaLoaded_) {
        return false;
    }

    if (state_ != PlayerState::PLAYING) {
        return false;
    }

    state_ = PlayerState::PAUSED;
    return true;
}

bool MediaPlayer::stop() {
    if (!mediaLoaded_) {
        return false;
    }

    state_ = PlayerState::STOPPED;
    positionSeconds_ = 0;

    return true;
}

bool MediaPlayer::forward(int seconds) {
    if (!mediaLoaded_) {
        return false;
    }

    if (seconds <= 0) {
        return false;
    }

    positionSeconds_ += seconds;

    return true;
}

bool MediaPlayer::rewind(int seconds) {
    if (!mediaLoaded_) {
        return false;
    }

    if (seconds <= 0) {
        return false;
    }

    positionSeconds_ -= seconds;

    if (positionSeconds_ < 0) {
        positionSeconds_ = 0;
    }

    return true;
}

PlayerState MediaPlayer::getState() const {
    return state_;
}

int MediaPlayer::getPosition() const {
    return positionSeconds_;
}

std::string MediaPlayer::getMediaUrl() const {
    return mediaUrl_;
}
