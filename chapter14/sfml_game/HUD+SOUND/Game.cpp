#include "Game.hpp"
#include <cstdlib>          // std::rand, std::srand
#include <ctime>            // std::time
#include <iostream>         // std::cerr
#include <string>           // std::string
Game::Game() : window(sf::VideoMode(800, 600), "Spaceship"),    //생성자 함수 구현, 초기화 리스트에서 window 객체를 생성, 해상도 800x600, 제목 "Spaceship"
player(400.f, 540.f), store("highscore.txt") {              // 초기화리스트에서 player 객체를 생성, 초기 위치 (400, 540), store 객체를 생성, 파일 이름 "highscore.txt"
	window.setFramerateLimit(60);                           // 프레임 속도를 60으로 제한
	std::srand(static_cast<unsigned>(std::time(nullptr)));  // 난수 생성기 초기화, 현재 시간을 시드로 사용하여 난수 생성, static_cast<unsigned>를 사용하여 time(nullptr)의 반환값을 unsigned로 변환
	best = store.load();        // 최고 점수를 불러옴
}

void Game::run() {              // run() 함수 구현, 게임 루프를 실행
	sf::Clock clock;            // sf::Clock 객체 생성, 시간 측정을 위해 사용, 현재 시간을 측정하고, 경과 시간을 계산하는 데 사용
	while (window.isOpen()) {   // 게임 창이 열려 있는 동안 반복
		float dt = clampValue(clock.restart().asSeconds(), 0.f, 0.05f);     // dt는 지난 프레임의 시간 간격을 초 단위로 나타냄, clampValue(spaceship.hpp에 정의)를 사용하여 dt를 0과 0.05 사이로 제한
		events();               // 이벤트 처리
		if (!window.isOpen()) break;    // 윈도우가 닫혔으면 루프 종료
		update(dt);             // 게임 상태 업데이트
		render();               // 게임 화면 렌더링
    }
}
void Game::events() {           // 이벤트 처리 함수 구현
	sf::Event event;            // sf::Event 객체 생성, 이벤트 정보를 저장
	while (window.pollEvent(event)) {   // 이벤트 큐에서 이벤트를 가져옴, 이벤트가 있으면 true 반환
		if (event.type == sf::Event::Closed) window.close();   // 창 닫기 이벤트 처리
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R && finished) reset();   // R 키를 눌렀고 게임이 종료된 상태이면 게임 재설정
    }
}

void Game::update(float dt) {   // 게임 상태 업데이트 함수 구현, dt는 지난 프레임의 시간 간격
	if (finished) return;       // 게임이 종료된 상태이면 업데이트하지 않음
	player.update(dt);          // 플레이어 우주선 상태 업데이트
	fireTimer += dt;            // 총알 발사 타이머 업데이트
	spawnTimer += dt;           // 적 생성 타이머 업데이트
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && fireTimer >= 0.22f) {    // 스페이스바가 눌렸고, 총알 발사 타이머가 0.22초 이상이면 총알 발사
		bullets.emplace_back(player.position());        // 총알 객체를 생성하여 bullets 벡터에 추가
		fireTimer = 0.f;                                // 총알 발사 타이머 초기화
        // [STEP 3] Play only when a bullet is created.
		sounds.fire();                                  // 총알 발사 사운드 재생
    }
	if (spawnTimer >= 0.8f) {           // 적 생성 타이머가 0.8초 이상이면 적 생성
		spawnEnemy();                   // 적 생성
		spawnTimer = 0.f;               // 적을 생성한 후 타이머 초기화
    }
	for (auto& e : enemies) e->update(dt);      // 모든 적 우주선 업데이트, enemies 벡터의 각 요소에 대해 update() 함수 호출
    for (auto& b : bullets) b.update(dt);      // 모든 총알 업데이트, bullets 벡터의 각 요소에 대해 update() 함수 호출
    collisions();                             // 충돌 처리
    removeOffscreenBullets();                 // 화면 밖으로 나간 총알 제거
    checkPlayerAndEscapedEnemies();          // 플레이어와 탈출한 적 확인
}

void Game::spawnEnemy() {           // 적 생성 함수 구현
	float x = static_cast<float>(30 + std::rand() % 741);       // 적 우주선의 x 좌표를 30~770 사이에서 랜덤하게 생성
	int type = std::rand() % 3;     // 적 우주선의 타입을 0~2 사이에서 랜덤하게 생성
	if (type == 0) enemies.push_back(std::make_unique<EnemySpaceship>(x, -20.f));   // EnemySpaceship 객체를 생성하여 enemies 벡터에 추가
    else if (type == 1) enemies.push_back(std::make_unique<FastEnemy>(x, -20.f));  // FastEnemy 객체를 생성하여 enemies 벡터에 추가
    else enemies.push_back(std::make_unique<ZigzagEnemy>(x, -20.f));               // ZigzagEnemy 객체를 생성하여 enemies 벡터에 추가
}
// Search using a normal loop; no STL search algorithm or lambda.
void Game::collisions() {           // 충돌 처리 함수 구현
	for (auto b = bullets.begin(); b != bullets.end();) {       // 모든 총알에 대해 반복, bullets 벡터의 각 요소에 대해 반복, b는 bullets 벡터의 반복자
		auto e = enemies.begin();               // for문의 초기값을 for문 밖에서 선언     
		for (; e != enemies.end(); ++e) {       // 모든 적 우주선에 대해 반복, enemies 벡터의 각 요소에 대해 반복, e는 enemies 벡터의 반복자
            // b points to Bullet; e points to unique_ptr<Spaceship>.
			if (b->getBounds().intersects((*e)->getBounds())) {     // 총알과 적 우주선이 충돌했는지 확인, b->getBounds()는 총알의 경계 사각형, (*e)->getBounds()는 적 우주선의 경계 사각형
                break;
            }
        }
		if (e != enemies.end()) {       // 충돌한 적 우주선이 있으면
			enemies.erase(e);           // 충돌한 적 우주선 제거
			b = bullets.erase(b);       // 충돌한 총알 제거
			addScore(10);               // 점수 추가
            // [STEP 3] Enemy destroyed.
			sounds.destroy();           // 적 우주선 파괴 사운드 재생
		}
		else {                        // 충돌한 적 우주선이 없으면 다음 총알로 이동
            ++b;
        }
    }
}

void Game::removeOffscreenBullets() {           // 화면 밖으로 나간 총알 제거 함수 구현
	for (auto b = bullets.begin(); b != bullets.end();) {   // 모든 총알에 대해 반복, bullets 벡터의 각 요소에 대해 반복, b는 bullets 벡터의 반복자
		if (b->isOutOfScreen()) b = bullets.erase(b);       // 화면 밖으로 나간 총알 제거, b->isOutOfScreen()는 총알이 화면 밖으로 나갔는지 확인
		else ++b;               // 화면 안에 있는 총알이면 다음 총알로 이동
    }
}
void Game::checkPlayerAndEscapedEnemies() {         // 플레이어와 적 우주선 충돌 및 탈출 처리 함수 구현
	for (auto e = enemies.begin(); e != enemies.end();) {   // 모든 적 우주선에 대해 반복, enemies 벡터의 각 요소에 대해 반복, e는 enemies 벡터의 반복자
		bool hit = player.getBounds().intersects((*e)->getBounds());    // 플레이어와 적 우주선이 충돌했는지 확인, player.getBounds()는 플레이어의 경계 사각형, (*e)->getBounds()는 적 우주선의 경계 사각형
		bool escaped = (*e)->getBounds().top > 600.f;       // 적 우주선이 화면 밖으로 나갔는지 확인, (*e)->getBounds().top은 적 우주선의 상단 좌표, 600.f는 화면 높이
		if (hit || escaped) {           // 충돌했거나 화면 밖으로 나간 적 우주선이면
			e = enemies.erase(e);       // 충돌했거나 화면 밖으로 나간 적 우주선 제거
            // [STEP 3] Player collision, not an escaped enemy.
			if (hit) sounds.hit();      // 플레이어와 적 우주선 충돌 사운드 재생
			loseLife();                 // 목숨 감소
			if (finished) break;        // 게임이 종료되었으면 반복문 종료
        } else {
			++e;            // 충돌하지 않았고 화면 밖으로 나가지 않은 적 우주선이면 다음 적 우주선으로 이동
        }
    }
}

void Game::addScore(int points) {       // 점수 추가 함수 구현
	score += points;                    // 점수 증가
	if (score > best) {                 // 최고 점수 갱신
		best = score;					// 최고 점수 업데이트
		if (!store.save(best)) std::cerr << "High score save failed\n";		// 최고 점수 저장, 실패 시 에러 메시지 출력
    }
}
void Game::loseLife() {
    --lives;
    if (lives == 0) finished = true;   // 목숨이 0이 되면 게임 종료
}
void Game::reset() {		// 게임 상태 초기화 함수 구현
	enemies.clear();		// 적 우주선 벡터 초기화
	bullets.clear();		// 총알 벡터 초기화
	player.reset();			// 플레이어 상태 초기화
	score = 0;				// 점수 초기화
	lives = 3;				// 목숨 초기화
	finished = false;		// 게임 종료 상태 초기화
	fireTimer = 0.f;		// 총알 발사 타이머 초기화
	spawnTimer = 0.f;		// 적 생성 타이머 초기화
}

void Game::render() {				// 게임 화면 렌더링 함수 구현
	window.clear(sf::Color(15, 20, 35));		// 배경색을 어두운 파란색으로 설정
	player.draw(window);						// 플레이어 우주선 그리기
	for (const auto& e : enemies) e->draw(window);		// 모든 적 우주선 그리기, enemies 벡터의 각 요소를 하나씩 가져와서 draw() 함수를 호출하여 그리기
	for (const auto& b : bullets) b.draw(window);		// 모든 총알 그리기, bullets 벡터의 각 요소를 하나씩 가져와서 draw() 함수를 호출하여 그리기
    // Display game information in the window title in every stage.
	std::string status = "Score: " + std::to_string(score)		// 점수, 최고점수, 목숨수를 문자열로 변환하여 status 변수에 저장
        + " | Best: " + std::to_string(best)
        + " | Lives: " + std::to_string(lives);
	if (finished) status += " | GAME OVER - R: Restart";		// 게임 종료 상태이면 "GAME OVER - R: Restart" 문자열을 status 변수에 추가
	window.setTitle(status);			// 게임 창의 제목을 status 변수로 설정
    // [STEP 2] Pass game state to HUD and draw it last.
	hud.update(score, best, lives, finished);		// HUD 업데이트, 점수, 최고점수, 목숨수, 게임 종료 상태를 전달
	hud.draw(window);								// HUD 그리기, window 객체를 전달하여 draw() 함수 호출
	window.display();								// 화면에 그린 내용을 표시, 실제로 화면에 출력
}
