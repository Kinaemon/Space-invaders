#pragma once
#include "World.h"
#include "Input.h"
#include "Renderer.h"

enum class GameState{
    PLAYING,
    PAUSED,
    VICTORY,
    DEFEAT,
    QUIT
};


class Game{
private:
    static constexpr int HUD_HEIGHT = 2;

    Renderer renderer;
    World world;
    GameState state;

    void render();
    void processInput();
    void renderObject(const GameObject& obj);
    void renderState();
    void renderHUD();
public:
    Game();
    void run();
};
