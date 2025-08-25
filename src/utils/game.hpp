#pragma once

#include "types/CosmicObject.hpp"
#include <utils/environment.hpp>
#include <vector>

class Game {
    const int object_count;

  private:
    std::vector<CosmicObject> cosmic_objects;
    Environment::Dimensions wsize;

    int view_radius;
    int zoom;

    double x_rotation;
    double y_rotation;
    double z_rotation;

    double rotation_distance;

  public:
    Game(const int object_count);
    void draw();
    void step();
    Environment::Dimensions set_wsize(Environment::Dimensions wsize);
};
