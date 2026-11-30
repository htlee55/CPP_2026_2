#pragma once
#include <SFML/Graphics.hpp>
class Spaceship {
protected:
    sf::CircleShape shape;
    float speed;
public:
    Spaceship(float x, float y, float speed);
    virtual ~Spaceship() = default;
    virtual void update(float dt) = 0;
    void draw(sf::RenderWindow& w) const { w.draw(shape); }
    sf::FloatRect bounds() const { return shape.getGlobalBounds(); }
    sf::Vector2f position() const { return shape.getPosition(); }
};
class PlayerSpaceship : public Spaceship {
public:
    PlayerSpaceship(float x, float y);
    void update(float dt) override;
};
class EnemySpaceship : public Spaceship {
public:
    EnemySpaceship(float x, float y, float speed = 100.f);
    void update(float dt) override;
};
class FastEnemy : public EnemySpaceship {
public:
    FastEnemy(float x, float y);
};
class ZigzagEnemy : public EnemySpaceship {
    float elapsed = 0.f;
    float center;
public:
    ZigzagEnemy(float x, float y);
    void update(float dt) override;
};
