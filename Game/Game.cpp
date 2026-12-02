#include "Game.h"
#include <thread>
#include <chrono>
#include <string>

Game::Game():
    world(renderer.getWidth(), renderer.getHeight()),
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
    renderer.draw(obj.getX(), obj.getY(), obj.getSymbol());
}

void Game::renderState(){
    switch (state){
        case GameState::PAUSED:
            renderer.draw((world.getWidth() - 6) / 2, world.getHeight() / 2, "PAUSED");
            break;
        case GameState::VICTORY:
            renderer.draw((world.getWidth() - 8) / 2, world.getHeight() / 2, "VICTORY!");
            break;
        case GameState::DEFEAT:
            renderer.draw((world.getWidth() - 9) / 2, world.getHeight() / 2, "DEFEAT :(");
            break;
        default: break;
    }

}

void Game::render(){
    renderer.clear();
    renderObject(world.getPlayer());
    for (const auto& bullet : world.getBullets())
        renderObject(bullet);
    for (const auto& enemy : world.getEnemies())
        renderObject(enemy);
    renderState();
    renderer.display();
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