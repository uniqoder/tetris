#pragma once

namespace tetris
{
    enum class InputAction
    {
        None,
        MoveLeft,
        MoveRight,
        SpeedUp,
        Rotate,
        Drop,
        Quit,
        Restart
    };

    InputAction get_input();
}