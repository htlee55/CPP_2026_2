#pragma once
#include <SFML/Audio.hpp>
class SoundManager {            // 사운드 관리 클래스
	sf::SoundBuffer fireBuffer, hitBuffer, destroyBuffer;       // 사운드 버퍼
	sf::Sound fireSound, hitSound, destroySound;        // 사운드 객체
	bool fireReady, hitReady, destroyReady;             // 사운드 준비 상태
public:
	SoundManager();             // 생성자, 사운드 버퍼 로드 및 사운드 객체 초기화, 구현은	SoundManager.cpp에 있음
	void fire();				// 발사 사운드 재생, 구현은	SoundManager.cpp에 있음
	void hit();					// 적중 사운드 재생, 구현은	SoundManager.cpp에 있음
	void destroy();				// 적 파괴 사운드 재생, 구현은	SoundManager.cpp에 있음
};
