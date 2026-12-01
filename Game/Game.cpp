#include "Game.h"
#include <thread>
#include <chrono>

Game::Game():
    world(renderer.getWidth(), renderer.getHeight()),
    running(false){}

void Game::processInput(){
    Action act = Input::getAction();

    switch(act){
        case Action::MoveLeft:
            world.playerMove(-1);
            break;
        case Action::MoveRight:
            world.playerMove(1);
            break;
        case Action::Shoot:
            world.playerShoot();
            break;
        case Action::Quit:
            running = false;
            break;
        default: break;
    }
}

void Game::renderObject(const GameObject& obj){
    renderer.draw(obj.getX(), obj.getY(), obj.getSymbol());
}

void Game::render(){
    renderer.clear();
    renderObject(world.getPlayer());
    for (const auto& bullet : world.getBullets())
        renderObject(bullet);
    for (const auto& enemy : world.getEnemies())
        renderObject(enemy);
    renderer.display();
}

void Game::run(){   
    if (world.spawnWave(3, 5, 3, 2)){
        running = true;
    }   
    std::chrono::time_point prev_time = std::chrono::steady_clock::now();

    while (running){
        std::chrono::time_point cur_time = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(cur_time - prev_time).count();
        prev_time = cur_time;

        processInput();

        if (!running)
            break;
        
        world.update(dt);
        render();

        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        
        if (world.getEnemies().empty()){
            running = false;
            break;
        }
    }
}