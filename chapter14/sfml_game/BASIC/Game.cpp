#include "Game.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
Game::Game() : window(sf::VideoMode(800, 600), "Spaceship"),    // 윈도우 생성,   
player(400.f, 540.f), store("highscore.txt") {              // 플레이어 우주선 초기 위치 설정, 최고 점수 저장 파일 지정
	window.setFramerateLimit(60);                           // 프레임 제한 설정
	std::srand(static_cast<unsigned>(std::time(nullptr)));  // 난수 생성기 초기화, static_cast<변환할 자료형>(변환할 값)
	best = store.load();            // 최고 점수 로드
}
void Game::run() {          // 게임 루프 실행
	sf::Clock clock;                    // 게임 루프를 위한 시계 생성            
	while (window.isOpen()) {           // 윈도우가 열려 있는 동안 게임 루프 반복
		float dt = clampValue(clock.restart().asSeconds(), 0.f, 0.05f);     // dt 계산, 0.05초 이상이면 0.05초로 제한, spaceship.hpp에 정의된 clampValue() 함수 사용, 값이 너무 크면 게임이 느려지거나 빨라질 수 있으므로 제한
		events();                       // 이벤트 처리
		if (!window.isOpen()) break;        // 윈도우가 닫혔으면 루프 종료
		update(dt);                     // 게임 상태 업데이트
        render();                       // 화면 렌더링
    }
}
void Game::events() {                   // 이벤트 처리
	sf::Event event;                    // 이벤트 객체 생성, 이벤트 정보를 담는 구조체    
	while (window.pollEvent(event)) {                           // 이벤트 큐에서 이벤트를 가져와 처리
		if (event.type == sf::Event::Closed) window.close();    // 윈도우 닫기 이벤트 처리
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R && finished) reset();    // R 키를 눌렀고 게임이 종료되었으면 리셋
    }
}
void Game::update(float dt) {           // 게임 상태 업데이트
	if (finished) return;               // 게임이 종료되었으면 업데이트하지 않음
	player.update(dt);                  // 플레이어 우주선 업데이트
    fireTimer += dt;
    spawnTimer += dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && fireTimer >= 0.22f) {
        bullets.emplace_back(player.position());
        fireTimer = 0.f;
    }
	if (spawnTimer >= 0.8f) {       // 0.8초마다 적 우주선 생성
		spawnEnemy();               // 적 우주선 생성
		spawnTimer = 0.f;           // 타이머 초기화, spawnTimer를 0으로 초기화하여 다음 적 우주선 생성까지의 시간을 측정
    }
	for (auto& e : enemies) e->update(dt);      // 모든 적 우주선 업데이트
    for (auto& b : bullets) b.update(dt);       // 모든 총알 업데이트
    collisions();                               // 충돌 처리
    removeOffscreenBullets();                   // 화면 밖으로 나간 총알 제거
    checkPlayerAndEscapedEnemies();             // 플레이어와 탈출한 적 확인    
}
void Game::spawnEnemy() {           // 적 우주선 생성
	float x = static_cast<float>(30 + std::rand() % 741);       // 적 우주선의 x 좌표를 30~770 사이에서 랜덤하게 생성
    int type = std::rand() % 3;       // 적 우주선의 타입을 0~2 사이에서 랜덤하게 선택
	if (type == 0) enemies.push_back(std::make_unique<EnemySpaceship>(x, -20.f));   // EnemySpaceship 생성, std::make_unique()는 C++14에서 도입된 함수로, 동적 메모리 할당과 객체 생성을 동시에 수행
	else if (type == 1) enemies.push_back(std::make_unique<FastEnemy>(x, -20.f));   // FastEnemy 생성
    else enemies.push_back(std::make_unique<ZigzagEnemy>(x, -20.f));                // ZigzagEnemy 생성
}
void Game::collisions() {               // 충돌 처리
    for (auto b = bullets.begin(); b != bullets.end();) {
        auto e = enemies.begin();
        for (; e != enemies.end(); ++e) {
            // b points to Bullet; e points to unique_ptr<Spaceship>.
            if (b->getBounds().intersects((*e)->getBounds())) {
                break;
            }
        }
        if (e != enemies.end()) {
            enemies.erase(e);
            b = bullets.erase(b);
            addScore(10);
        } else {
            ++b;
        }
    }
}
void Game::removeOffscreenBullets() {               // 화면 밖으로 나간 총알 제거
    for (auto b = bullets.begin(); b != bullets.end();) {
        if (b->isOutOfScreen()) b = bullets.erase(b);
        else ++b;
    }
}
void Game::checkPlayerAndEscapedEnemies() {         // 플레이어와 탈출한 적 확인
    for (auto e = enemies.begin(); e != enemies.end();) {
        bool hit = player.getBounds().intersects((*e)->getBounds());
        bool escaped = (*e)->getBounds().top > 600.f;
        if (hit || escaped) {
            e = enemies.erase(e);
            loseLife();
            if (finished) break;
        } else {
            ++e;
        }
    }
}
void Game::addScore(int points) {                   // 점수 추가
    score += points;
    if (score > best) {
        best = score;
        if (!store.save(best)) std::cerr << "High score save failed\n";
    }
}
void Game::loseLife() {                             // 목숨 감소
    --lives;
    if (lives == 0) finished = true;
}
void Game::reset() {                                // 게임 초기화
    enemies.clear();
    bullets.clear();
    player.reset();
    score = 0;
    lives = 3;
    finished = false;
    fireTimer = 0.f;
    spawnTimer = 0.f;
}
void Game::render() {                               // 화면 렌더링
    window.clear(sf::Color(15, 20, 35));
    player.draw(window);
    for (const auto& e : enemies) e->draw(window);
    for (const auto& b : bullets) b.draw(window);
    // Display game information in the window title in every stage.
    std::string status = "Score: " + std::to_string(score)
        + " | Best: " + std::to_string(best)
        + " | Lives: " + std::to_string(lives);
    if (finished) status += " | GAME OVER - R: Restart";
    window.setTitle(status);
    window.display();
}
