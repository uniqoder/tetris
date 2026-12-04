#pragma once

namespace tetris
{
    enum class InputAction
    {
        None,
        MoveLeft,
        MoveRight,
        SoftDrop,
        Rotate,
        HardDrop,
        Quit
    };

    InputAction get_input();
}