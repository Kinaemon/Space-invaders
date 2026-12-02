#pragma once
#include "World.h"
#include "Input.h"
#include "Renderer.h"
#include "WaveConfig.h"

enum class GameState{
    PLAYING,
    PAUSED,
    VICTORY,
    DEFEAT,
    QUIT,
    ERROR
};


class Game{
private:
    static constexpr int HUD_HEIGHT = 2;

    Renderer renderer;
    World world;
    GameState state;
    int curWave = 1;
    int difficulty = 1;
    static constexpr int MAX_WAVES = 5;

    void render();
    void processInput();
    void renderObject(const GameObject& obj);
    void renderState();
    void renderHUD();
    void startNextWave();
    WaveConfig createWaveConfig(int difficulty);
    void startNewGame();
public:
    Game();
    void run();
};
