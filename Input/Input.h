#pragma once

enum class Action{
    None,
    MoveLeft,
    MoveRight,
    Shoot,
    Pause,
    Quit
};

class Input{
public:
    static Action getAction();
};