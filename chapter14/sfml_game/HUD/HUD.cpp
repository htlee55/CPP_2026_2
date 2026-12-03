#include "HUD.hpp"
#include <string>
#include <iostream>

HUD::HUD() {            // 생성자
	ready = font.loadFromFile("OpenSans-Bold.ttf");         // 폰트 로드
    if (ready) {
		text.setFont(font);                                 // 텍스트에 폰트 설정
		text.setCharacterSize(20);                          // 텍스트 크기 설정
		text.setFillColor(sf::Color::White);                // 텍스트 색상 설정
		text.setPosition(12.f, 8.f);                        // 텍스트 위치 설정
    } else {
        std::cerr << "HUD font missing. See window title.\n";
    }
}

void HUD::update(int score, int best, int lives, bool finished) {   // HUD 업데이트 함수, 점수, 최고점수, 목숨수, 게임 종료 상태를 전달
	if (!ready) return;             // 폰트 로드 실패 시 함수 종료
	std::string status = "Score: " + std::to_string(score)  // 점수, 최고점수, 목숨수를 문자열로 변환하여 status 변수에 저장
        + "   Best: " + std::to_string(best)
        + "   Lives: " + std::to_string(lives);
	if (finished) status += "\nGAME OVER - R: Restart";		// 게임 종료 상태이면 "GAME OVER - R: Restart" 문자열을 status 변수에 추가
	text.setString(status);         // 텍스트에 status 문자열 설정
}

void HUD::draw(sf::RenderWindow& window) const {			// HUD 그리기 함수, 게임 창을 전달
	if (ready) window.draw(text);							// 폰트 로드 성공 시 텍스트 그리기
}
