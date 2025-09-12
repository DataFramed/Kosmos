/*
Kosmos is a 3D TUI game about space.
Copyright (C) 2024 - queenoworld

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "input.hpp"
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#include "environment.hpp"

enum input_codes : int {
    // TILT_UP
    UP = 65,
    KEY_W = 119,

    //TILT_DOWN
    DOWN = 66,
    KEY_S = 115,

    // TILT_RIGHT
    RIGHT = 67,
    KEY_D = 100,

    // TILT_LEFT
    LEFT = 68,
    KEY_A = 97,

    // ROTATE_CCW
    KEY_Q = 113,

    // ROTATE_CW
    KEY_E = 101,

    // ZOOM_OUT
    KEY_Z = 122,

    // ZOOM_IN
    KEY_X = 120,

    // ZOOM_RESET
    KEY_C = 99,

    // ROTATE_FASTER
    KEY_PLUS = 61,

    // ROTATE_SLOWER
    KEY_MINUS = 45,

    // ROTATE_DEFAULT
    KEY_ZERO = 48,

    // SHOW_INFO
    KEY_SPACE = 32,

    // SHOW_COORDS
    KEY_ENTER = 10,

    // Not bound
    KEY_SHIFT_Z = 90,
    KEY_SHIFT_X = 88,
};

using namespace Input;

Command Input::await_command()
{
    int key = Environment::await_keypress();

    switch (key)
    {
    case UP:
    case KEY_W: 
        return Command::TILT_UP;
        break;
    
    case DOWN:
    case KEY_S:
        return Command::TILT_DOWN;
        break;

    case RIGHT:
    case KEY_D:
        return Command::TILT_RIGHT;
        break;

    case LEFT:
    case KEY_A:
        return Command::TILT_LEFT;
        break;

    case KEY_Q:
        return Command::ROTATE_CCW;
        break;

    case KEY_E:
        return Command::ROTATE_CW;
        break;

    case KEY_Z:
        return Command::ZOOM_OUT;
        break;

    case KEY_X:
        return Command::ZOOM_IN;
        break;

    case KEY_C:
        return Command::ZOOM_RESET;
        break;

    case KEY_PLUS:
        return Command::ROTATE_FASTER;
        break;

    case KEY_MINUS:
        return Command::ROTATE_SLOWER;
        break;

    case KEY_ZERO:
        return Command::ROTATE_DEFAULT;
        break;

    case KEY_SPACE:
        return Command::SHOW_INFO;
        break;

    case KEY_ENTER:
        return Command::SHOW_COORDS;
        break;
        
    default:
        // No key binding defined...
        break;
    }

    // Unhandled keypress...
    return Command::UNBOUND_KEY;
}

