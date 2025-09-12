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

#include "utils/game.hpp"

using namespace Environment;

int main() {

    Environment::handling(InputHandling::ByKey);
    Environment::echo(false);
    
    Game game(3000);

    auto& terminal_callback = Environment::TerminalCallbackHandler::getInstance();

    auto redraw = [&](int foo)
    {
        // Get terminal dimensions & update game settings
        auto wsize = Environment::getTerminalSize();
        game.set_wsize(wsize);

        // Trigger immediate re-draw
        game.draw();
    };

    terminal_callback.attach_callback(redraw);

    while (true) {

        if (!terminal_callback.is_active())
        {
            auto wsize = Environment::getTerminalSize();
            game.set_wsize(wsize);
        }

        game.draw();
        game.step();
    }
}
