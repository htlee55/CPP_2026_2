#include "SoundManager.hpp"
SoundManager::SoundManager() {          // 생성자 구현, 사운드 버퍼 로드 및 사운드 객체 초기화
	fireReady = fireBuffer.loadFromFile("sounds/fire.wav");         // 사운드 버퍼 로드
	hitReady = hitBuffer.loadFromFile("sounds/hit.wav");            // 사운드 버퍼 로드
	destroyReady = destroyBuffer.loadFromFile("sounds/destroy.wav");    // 사운드 버퍼 로드
	if (fireReady) fireSound.setBuffer(fireBuffer);					// 사운드 객체 초기화
	if (hitReady) hitSound.setBuffer(hitBuffer);					// 사운드 객체 초기화
    if (destroyReady) destroySound.setBuffer(destroyBuffer);		// 사운드 객체 초기화	
}
void SoundManager::fire() { if (fireReady) fireSound.play(); }		// fire()함수 구현, 발사 사운드 재생
void SoundManager::hit() { if (hitReady) hitSound.play(); }			// hit()함수 구현, 적중 사운드 재생
void SoundManager::destroy() { if (destroyReady) destroySound.play(); }	// destroy()함수 구현, 적 파괴 사운드 재생