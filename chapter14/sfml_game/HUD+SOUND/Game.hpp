#pragma once
#include <vector>
#include <memory>
#include "Spaceship.hpp"
#include "Bullet.hpp"
#include "ScoreStore.hpp"
// [STEP 2] HUD class
#include "HUD.hpp"
// [STEP 3] SoundManager class
#include "SoundManager.hpp"
class Game {
    sf::RenderWindow window;
    PlayerSpaceship player;
    std::vector<std::unique_ptr<Spaceship>> enemies;
    std::vector<Bullet> bullets;
    ScoreStore store;
    // [STEP 2] HUD object
    HUD hud;
    // [STEP 3] SoundManager object
    SoundManager sounds;
    int score = 0, best = 0, lives = 3;
    bool finished = false;
    float fireTimer = 0.f, spawnTimer = 0.f;
    void events();
    void update(float dt);
    void render();
    void spawnEnemy();
    void collisions();
    void removeOffscreenBullets();
    void checkPlayerAndEscapedEnemies();
    void addScore(int points);
    void loseLife();
    void reset();
public:
    Game();
    void run();
};
