#include "SoundManager.hpp"
SoundManager::SoundManager() {
    fireReady = fireBuffer.loadFromFile("sounds/fire.wav");
    hitReady = hitBuffer.loadFromFile("sounds/hit.wav");
    destroyReady = destroyBuffer.loadFromFile("sounds/destroy.wav");
    if (fireReady) fireSound.setBuffer(fireBuffer);
    if (hitReady) hitSound.setBuffer(hitBuffer);
    if (destroyReady) destroySound.setBuffer(destroyBuffer);
}
void SoundManager::fire() { if (fireReady) fireSound.play(); }
void SoundManager::hit() { if (hitReady) hitSound.play(); }
void SoundManager::destroy() { if (destroyReady) destroySound.play(); }
