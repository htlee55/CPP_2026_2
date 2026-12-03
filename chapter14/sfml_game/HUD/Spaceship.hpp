#pragma once
#include <SFML/Graphics.hpp>

template<class T>       // 템플릿 함수, T 타입의 value를 low와 high 사이로 제한
T clampValue(T value, T low, T high) {      // value를 low와 high 사이로 제한하는 함수
	if (value < low) return low;            // value가 low보다 작으면 low를 반환
    if (value > high) return high;          // value가 high보다 크면 high를 반환
    return value;                           // value가 low와 high 사이이면 value를 반환
}

class Spaceship {               // 우주선 클래스
protected:
	sf::CircleShape shape;      // 우주선 모양을 나타내는 원형 도형
	float speed;                // 우주선 속도
public:
	Spaceship(float x, float y, float speed, sf::Color color, bool down);       // 생성자, 우주선의 초기 위치(x, y), 속도(speed), 색상(color), 이동 방향(down)을 전달
	virtual ~Spaceship() = default;         // 가상 소멸자, 다형성을 위해 필요
	virtual void update(float dt) = 0;      // 순수 가상 함수, 자식 클래스에서 구현, 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격
	void draw(sf::RenderWindow& window) const;  // 우주선 그리기 함수, 게임 창을 전달, 구현은 cpp 파일에서
    sf::Vector2f position() const;          // 우주선의 현재 위치를 반환하는 함수, 구현은 cpp 파일에서
    sf::FloatRect getBounds() const;        // 우주선의 경계 사각형을 반환하는 함수, 구현은 cpp 파일에서
};
class PlayerSpaceship : public Spaceship {      // 플레이어 우주선 클래스, Spaceship 클래스를 상속
public:
	PlayerSpaceship(float x, float y);          // 생성자, 우주선의 초기 위치(x, y)를 전달
	void update(float dt) override;             // 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격, override 키워드로 부모 클래스의 가상 함수를 재정의
    void reset();								// 우주선의 상태를 초기화하는 함수 
};
class EnemySpaceship : public Spaceship {       // 적 우주선 클래스, Spaceship 클래스를 상속
public:
	EnemySpaceship(float x, float y);           // 생성자, 우주선의 초기 위치(x, y)를 전달
	void update(float dt) override;             // 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격, override 키워드로 부모 클래스의 가상 함수를 재정의
};
class FastEnemy : public Spaceship {			// 빠른 적 우주선 클래스, Spaceship 클래스를 상속
public:
    FastEnemy(float x, float y);				// 생성자, 우주선의 초기 위치(x, y)를 전달
    void update(float dt) override;				// 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격, override 키워드로 부모 클래스의 가상 함수를 재정의
};
class ZigzagEnemy : public Spaceship {			// 지그재그 적 우주선 클래스, Spaceship 클래스를 상속
    float direction = 1.f;
public:
    ZigzagEnemy(float x, float y);				// 생성자, 우주선의 초기 위치(x, y)를 전달		
	void update(float dt) override;				// 우주선의 상태를 업데이트하는 함수, dt는 지난 프레임의 시간 간격, override 키워드로 부모 클래스의 가상 함수를 재정의	
};
