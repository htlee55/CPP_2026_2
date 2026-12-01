#pragma once
#include <SFML/Graphics.hpp>

class HUD {
private:
    sf::Font font;
    sf::Text text;
    bool ready = false;
public:
    HUD();
    void update(int score, int best, int lives, bool finished);
    void draw(sf::RenderWindow& window) const;
};
