#pragma once

enum class Action{
    None,
    MoveLeft,
    MoveRight,
    Shoot,
    Pause,
    Quit,
    Restart
};

class Input{
public:
    static Action getAction();
};