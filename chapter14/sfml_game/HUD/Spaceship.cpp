#include "Spaceship.hpp"
Spaceship::Spaceship(float x, float y, float s, sf::Color color, bool down)     // 생성자, 우주선의 초기 위치(x, y), 속도(s), 색상(color), 이동 방향(down)을 전달
	: shape(19.f, 3), speed(s) {            // 초기화리스트, shape은 반지름 19.f, 점 개수 3인 원형 도형으로 초기화, speed는 s로 초기화  
	shape.setOrigin(19.f, 19.f);            // shape의 원점을 (19.f, 19.f)로 설정, 도형의 중심을 기준으로 회전 및 이동
	shape.setPosition(x, y);                // shape의 위치를 (x, y)로 설정
	shape.setFillColor(color);              // shape의 색상을 color로 설정
	if (down) shape.setRotation(180.f);     // down이 true이면 shape을 180도 회전, 즉 아래쪽을 향하게 함
}
void Spaceship::draw(sf::RenderWindow& window) const { window.draw(shape); }    // 우주선 그리기 함수, 게임 창을 전달, shape을 window에 그림
sf::Vector2f Spaceship::position() const { return shape.getPosition(); }        // 우주선의 현재 위치를 반환하는 함수, shape의 위치를 반환
sf::FloatRect Spaceship::getBounds() const { return shape.getGlobalBounds(); }  // 우주선의 경계 사각형을 반환하는 함수, shape의 전역 경계 사각형을 반환
PlayerSpaceship::PlayerSpaceship(float x, float y)          // 생성자, 우주선의 초기 위치(x, y)를 전달
    : Spaceship(x, y, 300.f, sf::Color::Green, false) {}    //
void PlayerSpaceship::update(float dt) {        // 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격
	sf::Vector2f p = position();                // shape의 현재 위치를 p에 저장
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) p.x -= speed * dt;      // 왼쪽 화살표 키가 눌리면 p.x를 speed * dt만큼 감소시킴, 즉 왼쪽으로 이동
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) p.x += speed * dt;     //
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) p.y -= speed * dt;        // 위쪽 화살표 키가 눌리면 p.y를 speed * dt만큼 감소시킴, 즉 위쪽으로 이동
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) p.y += speed * dt;      // 아래쪽 화살표 키가 눌리면 p.y를 speed * dt만큼 증가시킴, 즉 아래쪽으로 이동
	p.x = clampValue(p.x, 19.f, 781.f);         // p.x를 19.f와 781.f 사이로 제한, 즉 화면 밖으로 나가지 않도록 함
	p.y = clampValue(p.y, 65.f, 581.f);         // p.y를 65.f와 581.f 사이로 제한, 즉 화면 밖으로 나가지 않도록 함
	shape.setPosition(p);           // shape의 위치를 p로 설정, 즉 우주선의 위치를 업데이트
}
void PlayerSpaceship::reset() { shape.setPosition(400.f, 540.f); }		// 우주선의 상태를 초기화하는 함수, shape의 위치를 (400.f, 540.f)로 설정, 즉 우주선을 초기 위치로 되돌림
EnemySpaceship::EnemySpaceship(float x, float y)						// 생성자, 우주선의 초기 위치(x, y)를 전달
    : Spaceship(x, y, 110.f, sf::Color::Red, true) {}
void EnemySpaceship::update(float dt) { shape.move(0.f, speed * dt); }	// 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격, shape을 아래쪽으로 speed * dt만큼 이동
FastEnemy::FastEnemy(float x, float y)								// 생성자, 우주선의 초기 위치(x, y)를 전달
	: Spaceship(x, y, 210.f, sf::Color::Yellow, true) {
}			// speed를 210.f로 설정, 색상을 Yellow로 설정, down을 true로 설정
void FastEnemy::update(float dt) { shape.move(0.f, speed * dt); }	// 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격, shape을 아래쪽으로 speed * dt만큼 이동
ZigzagEnemy::ZigzagEnemy(float x, float y)				// 생성자, 우주선의 초기 위치(x, y)를 전달
	: Spaceship(x, y, 130.f, sf::Color::Cyan, true) {
}	// speed를 130.f로 설정, 색상을 Cyan로 설정, down을 true로 설정
void ZigzagEnemy::update(float dt) {					// 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격
	shape.move(direction * 150.f * dt, speed * dt);		// shape을 direction * 150.f * dt만큼 x축으로 이동, speed * dt만큼 y축으로 이동, 즉 지그재그로 이동
	sf::Vector2f p = position();				// shape의 현재 위치를 p에 저장
	if (p.x >= 781.f) direction = -1.f;			// p.x가 781.f 이상이면 direction을 -1.f로 설정, 즉 왼쪽으로 이동
	else if (p.x <= 19.f) direction = 1.f;		// p.x가 19.f 이하이면 direction을 1.f로 설정, 즉 오른쪽으로 이동
	p.x = clampValue(p.x, 19.f, 781.f);			// p.x를 19.f와 781.f 사이로 제한, 즉 화면 밖으로 나가지 않도록 함
	shape.setPosition(p);						// shape의 위치를 p로 설정, 즉 우주선의 위치를 업데이트
}
