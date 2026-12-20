#include "tetris/input.hpp"

#include <conio.h>
#include <cstdio>
#include <cctype>

namespace tetris
{
    char getch_nonblocking()
    {
        if (_kbhit())
        {
            return _getch();
        }

        return EOF;
    }

    InputAction get_input()
    {
        char input = getch_nonblocking();
        if (input == EOF)
            return InputAction::None;

        switch (std::tolower(static_cast<unsigned char>(input)))
        {
        case 'a':
            return InputAction::MoveLeft;
        case 'd':
            return InputAction::MoveRight;
        case 'w':
            return InputAction::Rotate;
        case 's':
            return InputAction::SpeedUp;
        case ' ':
            return InputAction::Drop;
        case 'p':
            return InputAction::TogglePause;
        case 'x':
            return InputAction::Quit;
        case 'r':
            return InputAction::Restart;
        case '+':
            return InputAction::ScaleUp;
        case '-':
            return InputAction::ScaleDown;
        case 't':
            return InputAction::CycleTheme;
        case '[':
            return InputAction::GravitySlower;
        case ']':
            return InputAction::GravityFaster;
        default:
            return InputAction::None;
        }
    }
} // namespace tetris
