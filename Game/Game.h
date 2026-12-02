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
    Renderer renderer;
    World world;
    GameState state;

    void render();
    void processInput();
    void renderObject(const GameObject& obj);
    void renderState();
public:
    Game();
    void run();
};
