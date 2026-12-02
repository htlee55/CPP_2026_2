#pragma once
#include <SFML/Graphics.hpp>

template<typename T>
T clampValue(T value, T low, T high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

class Spaceship {
protected:
    sf::CircleShape shape;
    float speed;
public:
    Spaceship(float x, float y, float speed, sf::Color color, bool down);
    virtual ~Spaceship() = default;
    virtual void update(float dt) = 0;
    void draw(sf::RenderWindow& window) const;
    sf::Vector2f position() const;
    sf::FloatRect getBounds() const;
};
class PlayerSpaceship : public Spaceship {
public:
    PlayerSpaceship(float x, float y);
    void update(float dt) override;
    void reset();
};
class EnemySpaceship : public Spaceship {
public:
    EnemySpaceship(float x, float y);
    void update(float dt) override;
};
class FastEnemy : public Spaceship {
public:
    FastEnemy(float x, float y);
    void update(float dt) override;
};
class ZigzagEnemy : public Spaceship {
    float direction = 1.f;
public:
    ZigzagEnemy(float x, float y);
    void update(float dt) override;
};
