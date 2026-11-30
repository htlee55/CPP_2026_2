#pragma once
#include <SFML/Graphics.hpp>
class Bullet {
    sf::RectangleShape shape;
public:
    explicit Bullet(sf::Vector2f p) : shape(sf::Vector2f(5.f,12.f)) {
        shape.setOrigin(2.5f,6.f); shape.setPosition(p.x,p.y-20.f);
        shape.setFillColor(sf::Color::Cyan);
    }
    void update(float dt) { shape.move(0.f,-420.f*dt); }
    void draw(sf::RenderWindow& w) const { w.draw(shape); }
    sf::FloatRect bounds() const { return shape.getGlobalBounds(); }
    bool outside() const { return shape.getPosition().y < -12.f; }
};
