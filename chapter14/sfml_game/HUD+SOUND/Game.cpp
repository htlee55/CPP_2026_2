#include "Game.hpp"
#include <algorithm>
#include <iostream>
#include <string>
Game::Game() : window(sf::VideoMode(800,600),"Spaceship") {
    window.setFramerateLimit(60);
    best=store.load();
    if (!hud.isReady()) updateTitle();
}
void Game::reset() {
    enemies.clear(); bullets.clear(); player=PlayerSpaceship(400.f,550.f);
    score=0; lives=3; wave=0; spawnTimer=0.f; fireTimer=0.f; finished=false;
}
void Game::spawn() {
    float x=100.f+static_cast<float>((wave%7)*100);
    switch(wave%3) {
    case 0: enemies.push_back(std::make_unique<EnemySpaceship>(x,-20.f)); break;
    case 1: enemies.push_back(std::make_unique<FastEnemy>(x,-20.f)); break;
    default: enemies.push_back(std::make_unique<ZigzagEnemy>(x,-20.f)); break;
    }
    wave=(wave+1)%21;
}
void Game::addScore(int points) {
    score+=points;
    if(score>best) { best=score; if(!store.save(best)) std::cerr<<"Save failed\n"; }
}
void Game::collisions() {
    for(auto b=bullets.begin(); b!=bullets.end();) {
        auto e=std::find_if(enemies.begin(),enemies.end(),[&](const auto& enemy){
            return b->bounds().intersects(enemy->bounds());
        });
        if(e!=enemies.end()) {
            enemies.erase(e);
            b=bullets.erase(b);
            addScore(10);
            sounds.playDestroy();
        }
        else ++b;
    }
    for(auto e=enemies.begin(); e!=enemies.end();) {
        bool hitPlayer = (*e)->bounds().intersects(player.bounds());
        if(hitPlayer || (*e)->position().y>620.f) {
            if(hitPlayer) sounds.playHit();
            e=enemies.erase(e); --lives;
            if(lives<=0) { finished=true; break; }
        } else ++e;
    }
}
void Game::update(float dt) {
    if(finished) return;
    player.update(dt);
    spawnTimer+=dt; fireTimer+=dt;
    if(spawnTimer>=0.9f) { spawn(); spawnTimer=0.f; }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && fireTimer>=0.22f) {
        bullets.emplace_back(player.position());
        sounds.playFire();
        fireTimer=0.f;
    }
    for(auto& e:enemies) e->update(dt);
    for(auto& b:bullets) b.update(dt);
    collisions();
    bullets.erase(std::remove_if(bullets.begin(),bullets.end(),[](const Bullet& b){return b.outside();}),bullets.end());
}
void Game::updateTitle() {
    window.setTitle("Score: "+std::to_string(score)+" | Best: "+std::to_string(best)+" | Lives: "+std::to_string(lives)+(finished?" | GAME OVER - R: restart":" | Arrows / Space"));
}
void Game::render() {
    window.clear(sf::Color(15,20,40));
    player.draw(window); for(const auto& e:enemies) e->draw(window);
    for(const auto& b:bullets) b.draw(window);
    hud.draw(window);
    window.display();
}
void Game::run() {
    sf::Clock clock;
    while(window.isOpen()) {
        float dt=std::min(clock.restart().asSeconds(),0.05f);
        sf::Event event;
        while(window.pollEvent(event)) {
            if(event.type==sf::Event::Closed) window.close();
            if(event.type==sf::Event::KeyPressed && event.key.code==sf::Keyboard::R && finished) reset();
        }
        if(!window.isOpen()) break;
        update(dt);
        hud.update(score, best, lives, finished);
        if (!hud.isReady()) updateTitle();
        render();
    }
}
