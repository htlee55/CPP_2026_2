#pragma once
#include <vector>
#include <memory>
#include "Spaceship.hpp"
#include "Bullet.hpp"
#include "ScoreStore.hpp"
// [STEP 2] HUD class
#include "HUD.hpp"
class Game {                    // 게임 클래스
	sf::RenderWindow window;    // 게임 창
	PlayerSpaceship player;     // 플레이어 우주선
	std::vector<std::unique_ptr<Spaceship>> enemies;        // 적 우주선 벡터
	std::vector<Bullet> bullets;        // 총알 벡터
	ScoreStore store;                   // 최고 점수 저장 객체
    // [STEP 2] HUD object
    HUD hud;                            // HUD 객체   
	int score = 0, best = 0, lives = 3;     // 점수, 최고 점수, 목숨 수
	bool finished = false;                  // 게임 종료 상태
	float fireTimer = 0.f, spawnTimer = 0.f;    // 총알 발사 타이머, 적 생성 타이머
	void events();              // 이벤트 처리 함수 prototype 선언 
	void update(float dt);      // 게임 상태 업데이트 함수 prototype 선언
    void render();              // 게임 화면 렌더링 함수 prototype 선언
    void spawnEnemy();          // 적 우주선 생성 함수 prototype 선언
    void collisions();          // 충돌 처리 함수 prototype 선언
    void removeOffscreenBullets(); // 화면 밖으로 나간 총알 제거 함수 prototype 선언
    void checkPlayerAndEscapedEnemies(); // 플레이어와 적 우주선 충돌 및 탈출 처리 함수 prototype 선언
    void addScore(int points);  // 점수 추가 함수 prototype 선언
    void loseLife();            // 목숨 감소 함수 prototype 선언
    void reset();               // 게임 상태 초기화 함수 prototype 선언
public:
	Game();                     // 생성자
	void run();					// 게임 실행 함수
};
