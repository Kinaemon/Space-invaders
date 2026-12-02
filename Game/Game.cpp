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
        case Action::Restart:
            if (state == GameState::VICTORY || state == GameState::DEFEAT || state == GameState::ERROR)
                startNewGame();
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
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT, "PAUSED");
            break;
        case GameState::VICTORY:
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT, "VICTORY! CONGRATULATE!");
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT + 1, "Press q to Quit");
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT + 2, "Press r to Restart");
            break;
        case GameState::DEFEAT:
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT, "GAME OVER :(");
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT + 1, "Press q to Quit");
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT + 2, "Press r to Restart");
            break;
        case GameState::ERROR:
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT, "NOT ENOUGH PLACE :(");
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT + 1, "Press q to Quit");
            renderer.drawCentered(world.getHeight() / 2 + HUD_HEIGHT + 2, "Press r to Restart");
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
    std::string out = "HP: " 
        + std::to_string(std::max(0, world.getPlayer().getHp()))
        + " ENEMIES: "
        + std::to_string(world.getEnemies().size())
        + " SCORE: "
        + std::to_string(world.getScore())
        + " WAVE: "
        + std::to_string(curWave);
    renderer.draw(0, 0, out);
    renderer.draw(0, 1, std::string(renderer.getWidth(), '-'));
}

void Game::startNewGame(){
    world = World(renderer.getWidth(), renderer.getHeight() - HUD_HEIGHT);
    curWave = 1;
    difficulty = 1;
    if (world.spawnWave(createWaveConfig(difficulty))){
        state = GameState::PLAYING;
    } else{
        state = GameState::ERROR;
    }
}

void Game::run(){
    startNewGame();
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
            if (world.defeat())
                state = GameState::DEFEAT;
            else if (world.waveCleared())
                startNextWave();
        }

        render();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}

WaveConfig Game::createWaveConfig(int difficulty){
    WaveConfig config{};
    config.spacingX = 3;
    config.spacingY = 2;
    config.rows = 3 + (difficulty - 1) / 2;
    config.cols = 5 + (difficulty - 1) / 2;
    config.enemyHp = 10 * difficulty;
    config.enemyDamage = 20 + 5 * (difficulty - 1);
    config.enemyMoveDt = 0.5 - 0.05 * (difficulty - 1);
    config.enemyShootDt = 0.8 - 0.1 * (difficulty - 1);
    return config;
}

void Game::startNextWave(){
    if (curWave >= MAX_WAVES){
        state = GameState::VICTORY;
        return;
    }
    int nextDifficulty = difficulty + 1;
    if (!world.spawnWave(createWaveConfig(nextDifficulty))){
        state = GameState::ERROR;
        return;
    }
    ++curWave;
    difficulty = nextDifficulty;            
}