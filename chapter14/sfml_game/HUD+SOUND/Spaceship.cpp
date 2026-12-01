#include "Spaceship.hpp"
Spaceship::Spaceship(float x, float y, float s, sf::Color color, bool down)
    : shape(19.f, 3), speed(s) {
    shape.setOrigin(19.f, 19.f);
    shape.setPosition(x, y);
    shape.setFillColor(color);
    if (down) shape.setRotation(180.f);
}
void Spaceship::draw(sf::RenderWindow& window) const { window.draw(shape); }
sf::Vector2f Spaceship::position() const { return shape.getPosition(); }
sf::FloatRect Spaceship::getBounds() const { return shape.getGlobalBounds(); }
PlayerSpaceship::PlayerSpaceship(float x, float y)
    : Spaceship(x, y, 300.f, sf::Color::Green, false) {}
void PlayerSpaceship::update(float dt) {
    sf::Vector2f p = position();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) p.x -= speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) p.x += speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) p.y -= speed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) p.y += speed * dt;
    p.x = clampValue(p.x, 19.f, 781.f);
    p.y = clampValue(p.y, 65.f, 581.f);
    shape.setPosition(p);
}
void PlayerSpaceship::reset() { shape.setPosition(400.f, 540.f); }
EnemySpaceship::EnemySpaceship(float x, float y)
    : Spaceship(x, y, 110.f, sf::Color::Red, true) {}
void EnemySpaceship::update(float dt) { shape.move(0.f, speed * dt); }
FastEnemy::FastEnemy(float x, float y)
    : Spaceship(x, y, 210.f, sf::Color::Yellow, true) {}
void FastEnemy::update(float dt) { shape.move(0.f, speed * dt); }
ZigzagEnemy::ZigzagEnemy(float x, float y)
    : Spaceship(x, y, 130.f, sf::Color::Cyan, true) {}
void ZigzagEnemy::update(float dt) {
    shape.move(direction * 150.f * dt, speed * dt);
    sf::Vector2f p = position();
    if (p.x >= 781.f) direction = -1.f;
    else if (p.x <= 19.f) direction = 1.f;
    p.x = clampValue(p.x, 19.f, 781.f);
    shape.setPosition(p);
}
