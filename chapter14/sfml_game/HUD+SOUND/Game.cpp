#include "Game.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
Game::Game() : window(sf::VideoMode(800, 600), "Spaceship"),
    player(400.f, 540.f), store("highscore.txt") {
    window.setFramerateLimit(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    best = store.load();
}
void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clampValue(clock.restart().asSeconds(), 0.f, 0.05f);
        events();
        if (!window.isOpen()) break;
        update(dt);
        render();
    }
}
void Game::events() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R && finished) reset();
    }
}
void Game::update(float dt) {
    if (finished) return;
    player.update(dt);
    fireTimer += dt;
    spawnTimer += dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && fireTimer >= 0.22f) {
        bullets.emplace_back(player.position());
        fireTimer = 0.f;
        // [STEP 3] Play only when a bullet is created.
        sounds.fire();
    }
    if (spawnTimer >= 0.8f) {
        spawnEnemy();
        spawnTimer = 0.f;
    }
    for (auto& e : enemies) e->update(dt);
    for (auto& b : bullets) b.update(dt);
    collisions();
    removeOffscreenBullets();
    checkPlayerAndEscapedEnemies();
}
void Game::spawnEnemy() {
    float x = static_cast<float>(30 + std::rand() % 741);
    int type = std::rand() % 3;
    if (type == 0) enemies.push_back(std::make_unique<EnemySpaceship>(x, -20.f));
    else if (type == 1) enemies.push_back(std::make_unique<FastEnemy>(x, -20.f));
    else enemies.push_back(std::make_unique<ZigzagEnemy>(x, -20.f));
}
// Search using a normal loop; no STL search algorithm or lambda.
void Game::collisions() {
    for (auto b = bullets.begin(); b != bullets.end();) {
        auto e = enemies.begin();
        for (; e != enemies.end(); ++e) {
            // b points to Bullet; e points to unique_ptr<Spaceship>.
            if (b->getBounds().intersects((*e)->getBounds())) {
                break;
            }
        }
        if (e != enemies.end()) {
            enemies.erase(e);
            b = bullets.erase(b);
            addScore(10);
            // [STEP 3] Enemy destroyed.
            sounds.destroy();
        } else {
            ++b;
        }
    }
}
void Game::removeOffscreenBullets() {
    for (auto b = bullets.begin(); b != bullets.end();) {
        if (b->isOutOfScreen()) b = bullets.erase(b);
        else ++b;
    }
}
void Game::checkPlayerAndEscapedEnemies() {
    for (auto e = enemies.begin(); e != enemies.end();) {
        bool hit = player.getBounds().intersects((*e)->getBounds());
        bool escaped = (*e)->getBounds().top > 600.f;
        if (hit || escaped) {
            e = enemies.erase(e);
            // [STEP 3] Player collision, not an escaped enemy.
            if (hit) sounds.hit();
            loseLife();
            if (finished) break;
        } else {
            ++e;
        }
    }
}
void Game::addScore(int points) {
    score += points;
    if (score > best) {
        best = score;
        if (!store.save(best)) std::cerr << "High score save failed\n";
    }
}
void Game::loseLife() {
    --lives;
    if (lives == 0) finished = true;
}
void Game::reset() {
    enemies.clear();
    bullets.clear();
    player.reset();
    score = 0;
    lives = 3;
    finished = false;
    fireTimer = 0.f;
    spawnTimer = 0.f;
}
void Game::render() {
    window.clear(sf::Color(15, 20, 35));
    player.draw(window);
    for (const auto& e : enemies) e->draw(window);
    for (const auto& b : bullets) b.draw(window);
    // Display game information in the window title in every stage.
    std::string status = "Score: " + std::to_string(score)
        + " | Best: " + std::to_string(best)
        + " | Lives: " + std::to_string(lives);
    if (finished) status += " | GAME OVER - R: Restart";
    window.setTitle(status);
    // [STEP 2] Pass game state to HUD and draw it last.
    hud.update(score, best, lives, finished);
    hud.draw(window);
    window.display();
}
