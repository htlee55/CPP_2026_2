#pragma once
#include <SFML/Audio.hpp>

class SoundManager {
private:
    sf::SoundBuffer fireBuffer, hitBuffer, destroyBuffer;
    sf::Sound fireSound, hitSound, destroySound;
    bool load(sf::SoundBuffer& buffer, sf::Sound& sound, const char* path);
public:
    SoundManager();
    void playFire();
    void playHit();
    void playDestroy();
};
