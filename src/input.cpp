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
        switch (std::tolower(getch_nonblocking()))
        {
        case 'a':
            return InputAction::MoveLeft;
        case 'd':
            return InputAction::MoveRight;
        case 'w':
            return InputAction::Rotate;
        case 's':
            return InputAction::SoftDrop;
        case ' ':
            return InputAction::HardDrop;
        case 'x':
            return InputAction::Quit;
        default:
            return InputAction::None;
        }
    }
} // namespace tetris
