#include "HUD.hpp"
#include <string>
#include <iostream>

HUD::HUD() {
    ready = font.loadFromFile("OpenSans-Bold.ttf");
    if (ready) {
        text.setFont(font);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::White);
        text.setPosition(12.f, 8.f);
    } else {
        std::cerr << "HUD font missing. See window title.\n";
    }
}

void HUD::update(int score, int best, int lives, bool finished) {
    if (!ready) return;
    std::string status = "Score: " + std::to_string(score)
        + "   Best: " + std::to_string(best)
        + "   Lives: " + std::to_string(lives);
    if (finished) status += "\nGAME OVER - R: Restart";
    text.setString(status);
}

void HUD::draw(sf::RenderWindow& window) const {
    if (ready) window.draw(text);
}
