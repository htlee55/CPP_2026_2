#include "SoundManager.hpp"
#include <iostream>

bool SoundManager::load(sf::SoundBuffer& buffer, sf::Sound& sound, const char* path) {
    if (!buffer.loadFromFile(path)) {
        std::cerr << "Cannot load sound: " << path << '\n';
        return false;
    }
    sound.setBuffer(buffer);
    sound.setVolume(45.f);
    return true;
}

SoundManager::SoundManager() {
    load(fireBuffer, fireSound, "sounds/fire.wav");
    load(hitBuffer, hitSound, "sounds/hit.wav");
    load(destroyBuffer, destroySound, "sounds/destroy.wav");
}

void SoundManager::playFire() {
    if (fireSound.getBuffer()) fireSound.play();
}
void SoundManager::playHit() {
    if (hitSound.getBuffer()) hitSound.play();
}
void SoundManager::playDestroy() {
    if (destroySound.getBuffer()) destroySound.play();
}
