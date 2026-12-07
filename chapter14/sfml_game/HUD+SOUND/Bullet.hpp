#pragma once
#include <SFML/Graphics.hpp>
class Bullet {
    sf::RectangleShape shape;
public:
    explicit Bullet(sf::Vector2f p) : shape(sf::Vector2f(4.f, 12.f)) {
        shape.setOrigin(2.f, 6.f);
        shape.setPosition(p.x, p.y - 20.f);
        shape.setFillColor(sf::Color::White);
    }
    void update(float dt) { shape.move(0.f, -450.f * dt); }
    void draw(sf::RenderWindow& window) const { window.draw(shape); }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    bool isOutOfScreen() const { return getBounds().top + getBounds().height < 0.f; }
};
