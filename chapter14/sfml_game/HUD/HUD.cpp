#include "HUD.hpp"
#include <iostream>
#include <string>

HUD::HUD() {
    ready = font.loadFromFile("OpenSans-Bold.ttf");
    if (!ready) {
        std::cerr << "Cannot load OpenSans-Bold.ttf\n";
        return;
    }
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);
    text.setPosition(10.f, 10.f);
}

void HUD::update(int score, int best, int lives, bool finished) {
    if (!ready) return;
    std::string status = "Score: " + std::to_string(score)
        + "   Best: " + std::to_string(best)
        + "   Lives: " + std::to_string(lives);

    if (finished)
        status += "\nGAME OVER - R: restart";
    else
        status += "\nLeft / Right: Move   Space: Fire";

    text.setString(status);
}

void HUD::draw(sf::RenderWindow& window) const {
    if (ready) window.draw(text);
}
