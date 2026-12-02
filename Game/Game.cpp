#include "Game.h"
#include <thread>
#include <chrono>
#include <string>

Game::Game():
    world(renderer.getWidth(), renderer.getHeight() - HUD_HEIGHT),
    state(GameState::QUIT){}

void Game::processInput(){
    Action act = Input::getAction();

    switch(act){
        case Action::Quit:
            state = GameState::QUIT;
            break;
        case Action::Pause:
            if (state == GameState::PLAYING)
                state = GameState::PAUSED;
            else if (state == GameState::PAUSED)
                state = GameState::PLAYING;
            break;
        case Action::MoveLeft:
            if (state == GameState::PLAYING)
                world.playerMove(-1);
            break;
        case Action::MoveRight:
            if (state == GameState::PLAYING)
                world.playerMove(1);
            break;
        case Action::Shoot:
            if (state == GameState::PLAYING)
                world.playerShoot();
            break;
        default: break;
    }
}

void Game::renderObject(const GameObject& obj){
    renderer.draw(obj.getX(), obj.getY() + HUD_HEIGHT, obj.getSymbol());
}

void Game::renderState(){
    switch (state){
        case GameState::PAUSED:
            renderer.drawCentered((world.getHeight() - HUD_HEIGHT) / 2, "PAUSED");
            break;
        case GameState::VICTORY:
            renderer.drawCentered((world.getHeight() - HUD_HEIGHT) / 2, "VICTORY! CONGRATULATE!");
            break;
        case GameState::DEFEAT:
            renderer.drawCentered((world.getHeight() - HUD_HEIGHT) / 2, "GAME OVER :(");
            break;
        default: break;
    }

}

void Game::render(){
    renderer.clear();
    renderHUD();
    if (world.getPlayer().isAlive())
        renderObject(world.getPlayer());
    for (const auto& bullet : world.getBullets())
        renderObject(bullet);
    for (const auto& enemy : world.getEnemies())
        renderObject(enemy);
    renderState();
    renderer.display();
}

void Game::renderHUD(){
    renderer.draw(0, 0, "HP:");
    renderer.draw(4, 0, std::to_string(std::max(0, world.getPlayer().getHp())));
    renderer.draw(8, 0, "ENEMIES:");
    renderer.draw(17, 0, std::to_string(world.getEnemies().size()));
    renderer.draw(0, 1, std::string(renderer.getWidth(), '-'));
}

void Game::run(){   
    if (world.spawnWave(3, 5, 3, 2)){
        state = GameState::PLAYING;
    }   
    std::chrono::time_point prev_time = std::chrono::steady_clock::now();

    while (state != GameState::QUIT){
        std::chrono::time_point cur_time = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(cur_time - prev_time).count();
        prev_time = cur_time;

        processInput();

        if (state == GameState::QUIT)
            break;
        
        if (state == GameState::PLAYING){
            world.update(dt);
            if (world.victory())
                state = GameState::VICTORY;
            if (world.defeat())
                state = GameState::DEFEAT;
        }

        render();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}