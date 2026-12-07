#pragma once
#include <vector>
#include <memory>
#include "Spaceship.hpp"
#include "Bullet.hpp"
#include "ScoreStore.hpp"
// [STEP 2] HUD class
#include "HUD.hpp"
// [STEP 3] SoundManager class
#include "SoundManager.hpp"
class Game {                        // 게임 클래스
	sf::RenderWindow window;        // 게임 창
	PlayerSpaceship player;         // 플레이어 우주선
	std::vector<std::unique_ptr<Spaceship>> enemies;  // 적 우주선들, 
	// 벡터(vector), unique_ptr 사용하여 동적 메모리 관리, 저장되는 객체는 Spaceship 클래스의 자식 클래스(FastEnemy, ZigzagEnemy 등), 부모 클래스 포인터를 통해 다형성(polymorphism) 활용
    std::vector<Bullet> bullets;   // 총알 벡터
    ScoreStore store;              // 최고 점수 저장 객체
    // [STEP 2] HUD object
	HUD hud;                            // HUD 객체
    // [STEP 3] SoundManager object
	SoundManager sounds;                // SoundManager 객체
	int score = 0, best = 0, lives = 3;         // 점수, 최고 점수, 목숨 수
	bool finished = false;                      // 게임 종료 상태
	float fireTimer = 0.f, spawnTimer = 0.f;    // 총알 발사 타이머, 적 생성 타이머
	void events();                      // 이벤트 처리 함수
    void update(float dt);              // 게임 상태 업데이트 함수
    void render();                     // 게임 화면 렌더링 함수
    void spawnEnemy();                 // 적 생성 함수
    void collisions();                // 충돌 처리 함수
    void removeOffscreenBullets();    // 화면 밖으로 나간 총알 제거 함수
    void checkPlayerAndEscapedEnemies(); // 플레이어와 화면을 벗어난 적 우주선 확인 함수
    void addScore(int points);        // 점수 추가 함수
    void loseLife();                  // 목숨 감소 함수
    void reset();                     // 게임 상태 초기화 함수
public:
	Game();             // 생성자, 구현은 cpp 파일에서
	void run();         // 게임 실행 함수, 구현은 cpp 파일에서
};
