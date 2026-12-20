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
        TogglePause,
        Quit,
        Restart,
        ScaleUp,
        ScaleDown,
        CycleTheme
    };

    InputAction get_input();
}