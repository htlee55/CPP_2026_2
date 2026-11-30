#pragma once
#include <SFML/Graphics.hpp>

// Displays the game state; does not own or change the game rules.
class HUD {
private:
    sf::Font font;
    sf::Text text;
    bool ready = false;

public:
    HUD();
    bool isReady() const { return ready; }
    void update(int score, int best, int lives, bool finished);
    void draw(sf::RenderWindow& window) const;
};
