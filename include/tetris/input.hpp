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
        Quit
    };

    InputAction get_input();
}