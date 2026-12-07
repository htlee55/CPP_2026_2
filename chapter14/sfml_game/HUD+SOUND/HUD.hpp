#pragma once
#include <SFML/Graphics.hpp>

class HUD {             // HUD class
private:
	sf::Font font;      // 폰트 객체
	sf::Text text;      // 텍스트 객체
	bool ready = false; // 폰트 로드 여부
public:
	HUD();				// 생성자, 구현은 cpp 파일에서
	void update(int score, int best, int lives, bool finished);		// HUD 업데이트 함수, 점수, 최고점수, 목숨수, 게임 종료 상태를 전달, 구현은 cpp 파일에서
	void draw(sf::RenderWindow& window) const;		// HUD 그리기 함수, 게임 창을 전달, 구현은 cpp 파일에서
};
