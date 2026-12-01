#pragma once
#include <SFML/Audio.hpp>
class SoundManager {
    sf::SoundBuffer fireBuffer, hitBuffer, destroyBuffer;
    sf::Sound fireSound, hitSound, destroySound;
    bool fireReady, hitReady, destroyReady;
public:
    SoundManager();
    void fire();
    void hit();
    void destroy();
};
