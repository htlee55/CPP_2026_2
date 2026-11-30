#pragma once
#include "Spaceship.hpp"
#include "Bullet.hpp"
#include "ScoreStore.hpp"
#include "HUD.hpp"
#include "SoundManager.hpp"
#include <vector>
#include <memory>
class Game {
    sf::RenderWindow window;
    PlayerSpaceship player{400.f,550.f};
    std::vector<std::unique_ptr<Spaceship>> enemies;
    std::vector<Bullet> bullets;
    ScoreStore store{"highscore.txt"};
    HUD hud;
    SoundManager sounds;
    int score=0, best=0, lives=3, wave=0;
    float spawnTimer=0.f, fireTimer=0.f;
    bool finished=false;
    void spawn();
    void update(float dt);
    void collisions();
    void render();
    void reset();
    void updateTitle();
    void addScore(int points);
public:
    Game();
    void run();
};
