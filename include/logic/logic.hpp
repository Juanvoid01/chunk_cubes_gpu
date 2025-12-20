#pragma once

#include <vector>
#include <glm/vec3.hpp>
#include "camera.hpp"

class Logic
{
public:

    Logic();


private:

    Camera camera;
    std::vector<int> object_ids;
    std::vector<glm::vec3> object_positions;
    std::vector<glm::vec3> object_velocities;

};