#include "utils/game.hpp"
#include "math/Coords.hpp"
#include "types/CosmicObject.hpp"
#include "utils/input.hpp"
#include "utils/tui.hpp"
#include <cmath>
#include <csignal>
#include <iomanip>
#include <iostream>



//Game *Game::me = nullptr;
Environment::Dimensions Game::set_wsize(Environment::Dimensions w) 
{ 
    wsize = w; 
    view_radius =
        std::min<unsigned short>(wsize.rows, (wsize.cols / 2)) / 2 - 1;
    
    return w; 
}


Game::Game(const int object_count) : object_count(object_count) {

    wsize = Environment::getTerminalSize();

    cosmic_objects =
        std::vector<CosmicObject>(object_count, CosmicObject({0, 0, 0}));

    for (int i = 0; i < object_count; i++) {
        cosmic_objects[i] = CosmicObject(random_spherical_coords());
    }

    view_radius =
        std::floor(std::min<int>(wsize.rows, (unsigned short)(wsize.cols / 2)) /
                   2) -
        1;


    zoom = view_radius * 2;

    x_rotation = 0.0;
    y_rotation = 0.0;
    z_rotation = 0.0;

    rotation_distance = 0.1;
}

void Game::step() {
    viewport_t view = viewport_t(
        2 * view_radius + 1, std::vector<CosmicObject>(
                                 2 * view_radius + 1, CosmicObject({0, 0, 0})));

    for (CosmicObject cosmic_object : cosmic_objects) {
        CartesianCoordinates xyz =
            spherical_to_cartesian_coords(cosmic_object.spherical_coords);

        double x = xyz.x * (zoom / (zoom - xyz.z));
        double y = xyz.y * (zoom / (zoom - xyz.z));

        if (x >= -(view_radius) && x <= view_radius && y >= -(view_radius) &&
            y <= view_radius) {
            view[y + view_radius][x + view_radius] = cosmic_object;
        }
    }

    using namespace Input;
    const Command input = await_command();

    switch (input) {
    case Command::TILT_UP: {
        x_rotation += rotation_distance;
        for (int i = 0; i < object_count; i++) {
            rotate(cosmic_objects[i].spherical_coords,
                   rotation_distance * (M_PI / 180), 0.00, 0.0);
        }
        break;
    }
    case Command::TILT_DOWN: {
        x_rotation -= rotation_distance;
        for (int i = 0; i < object_count; i++) {
            rotate(cosmic_objects[i].spherical_coords,
                   -rotation_distance * (M_PI / 180), 0.0, 0.0);
        }
        break;
    }
    case Command::TILT_RIGHT: {
        y_rotation += rotation_distance;
        for (int i = 0; i < object_count; i++) {
            rotate(cosmic_objects[i].spherical_coords, 0.0,
                   rotation_distance * (M_PI / 180), 0.0);
        }
        break;
    }
    case Command::TILT_LEFT: {
        y_rotation -= rotation_distance;
        for (int i = 0; i < object_count; i++) {
            rotate(cosmic_objects[i].spherical_coords, 0.0,
                   -rotation_distance * (M_PI / 180), 0.0);
        }
        break;
    }
    case Command::ROTATE_CCW: {
        z_rotation -= rotation_distance;
        for (int i = 0; i < object_count; i++) {
            rotate(cosmic_objects[i].spherical_coords, 0.0, 0.0,
                   -rotation_distance * (M_PI / 180));
        }
        break;
    }
    case Command::ROTATE_CW: {
        z_rotation += rotation_distance;
        for (int i = 0; i < object_count; i++) {
            rotate(cosmic_objects[i].spherical_coords, 0.0, 0.0,
                   rotation_distance * (M_PI / 180));
        }
        break;
    }
    case Command::ZOOM_OUT: {
        zoom -= 1;
        if (zoom < 1)
            zoom = 1;
        break;
    }
    case Command::ZOOM_IN: {
        zoom++;
        break;
    }
    case Command::ZOOM_RESET: {
        zoom = view_radius * 2;
        break;
    }
    case Command::ROTATE_FASTER: {
        rotation_distance += 0.1;
        break;
    }
    case Command::ROTATE_SLOWER: {
        rotation_distance -= 0.1;
        if (rotation_distance <= 0)
            rotation_distance = 0.1;
        break;
    }
    case Command::ROTATE_DEFAULT: {
        rotation_distance = 0.1;
        break;
    }
    case Command::SHOW_INFO: {
        CosmicObject *target = &view[view_radius][view_radius];
        if ((*target).Seed != 0) {
            std::cout << "\033[0;0f" << ansi_escape_codes::white_color()
                      << "Info" << "\nSeed: " << (*target).Seed
                      << "\nDistance: " << (*target).spherical_coords.radius
                      << "ly"
                      << "\nAbsolute Magnitude: " << (*target).AbsoluteMagnitude
                      << "\nApparent Magnitude: " << (*target).ApparentMagnitude
                      << "\nClass: " << (*target).Class
                      << "\nColor: " << (*target).Color << "#";
        }
        Environment::await_keypress();
        break;
    }
    case Command::SHOW_COORDS: {
        CosmicObject *target = &view[view_radius][view_radius];
        std::cout << (*target).spherical_coords.radius << " "
                  << (*target).spherical_coords.angle << " "
                  << (*target).spherical_coords.azimuth;
        break;
    }
    }

    if (std::abs(x_rotation) >= 360) {
        x_rotation = 0;
    } else if (std::abs(x_rotation) < 0) {
        x_rotation = M_PI;
    }

    if (std::abs(y_rotation) >= 360) {
        y_rotation = 0;
    } else if (std::abs(y_rotation) < 0) {
        y_rotation = M_PI;
    }

    if (std::abs(z_rotation) >= 360) {
        z_rotation = 0;
    } else if (std::abs(z_rotation) < 0) {
        z_rotation = M_PI;
    }
}

void Game::draw() {
    std::vector<std::vector<CosmicObject>> view =
        std::vector<std::vector<CosmicObject>>(
            2 * view_radius + 1,
            std::vector<CosmicObject>(2 * view_radius + 1,
                                      CosmicObject({0, 0, 0})));

    for (CosmicObject cosmic_object : cosmic_objects) {
        CartesianCoordinates xyz =
            spherical_to_cartesian_coords(cosmic_object.spherical_coords);

        double x = xyz.x * (zoom / (zoom - xyz.z));
        double y = xyz.y * (zoom / (zoom - xyz.z));

        if (x >= -(view_radius) && x <= view_radius && y >= -(view_radius) &&
            y <= view_radius) {
            view[y + view_radius][x + view_radius] = cosmic_object;
        }
    }

    std::stringstream framebuffer;
    framebuffer << SCREEN_OVERWRITE;

    for (int row = 0; row < 2 * view_radius + 1; row++) {
        for (int col = 0; col < 2 * view_radius + 1; col++) {
            if (row == view_radius && col == view_radius) {
                framebuffer << ansi_escape_codes::color_bg_n(232)
                            << ansi_escape_codes::slow_blink_opcode()
                            << view[row][col].Color << view[row][col].Symbol
                            << ansi_escape_codes::blink_off_opcode();
            } else if (row == view_radius || col == view_radius) {
                framebuffer << ansi_escape_codes::color_bg_n(233)
                            << view[row][col].Color << view[row][col].Symbol;
            } else {
                framebuffer << ansi_escape_codes::color_bg_n(232)
                            << view[row][col].Color << view[row][col].Symbol;
            }
        }
        framebuffer << '\n';
    }

    framebuffer << "" << ansi_escape_codes::reset << std::fixed
                << std::setprecision(2) << " X: " << x_rotation
                << " Y: " << y_rotation << " Z: " << z_rotation
                << " Zoom: " << zoom
                << " Rotation Distance: " << rotation_distance
                << " Seed: " << view[view_radius][view_radius].Seed
                << "                    ";

    std::cout << framebuffer.str() << std::flush;
}

