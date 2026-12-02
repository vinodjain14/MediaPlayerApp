#include "media_player.h"

#include <iostream>

int main() {
    MediaPlayer player;

    std::cout << "MediaPlayerApp Starting" << std::endl;

    if (!player.load("sample_video.mp4")) {
        std::cerr << "Failed to load media" << std::endl;
        return 1;
    }

    std::cout << "Loaded: "
              << player.getMediaUrl()
              << std::endl;

    player.play();

    std::cout << "Playback started"
              << std::endl;

    player.forward(30);

    std::cout << "Position: "
              << player.getPosition()
              << " seconds"
              << std::endl;

    player.pause();

    std::cout << "Playback paused"
              << std::endl;

    player.rewind(10);

    std::cout << "Position after rewind: "
              << player.getPosition()
              << " seconds"
              << std::endl;

    player.stop();

    std::cout << "Playback stopped"
              << std::endl;

    return 0;
}
