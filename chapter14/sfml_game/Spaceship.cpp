#include "Spaceship.hpp"
#include <algorithm>
#include <cmath>
Spaceship::Spaceship(float x,float y,float s) : shape(18.f, 3), speed(s) {
    shape.setOrigin(18.f,18.f); shape.setPosition(x,y);
}
PlayerSpaceship::PlayerSpaceship(float x,float y) : Spaceship(x,y,280.f) {
    shape.setFillColor(sf::Color::Green);
}
void PlayerSpaceship::update(float dt) {
    float dx = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) dx -= speed*dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) dx += speed*dt;
    shape.setPosition(std::clamp(position().x+dx,18.f,782.f),position().y);
}
EnemySpaceship::EnemySpaceship(float x,float y,float s) : Spaceship(x,y,s) {
    shape.setRotation(180.f); shape.setFillColor(sf::Color::Red);
}
void EnemySpaceship::update(float dt) { shape.move(0.f,speed*dt); }
FastEnemy::FastEnemy(float x,float y) : EnemySpaceship(x,y,210.f) {
    shape.setFillColor(sf::Color::Yellow);
}
ZigzagEnemy::ZigzagEnemy(float x,float y) : EnemySpaceship(x,y,140.f), center(x) {
    shape.setFillColor(sf::Color::Magenta);
}
void ZigzagEnemy::update(float dt) {
    elapsed += dt;
    shape.setPosition(center+45.f*std::sin(elapsed*4.f),position().y+speed*dt);
}
