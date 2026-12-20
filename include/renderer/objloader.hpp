# pragma once

#include "mesh.hpp"
#include <string>

namespace rf
{
    bool loadOBJ(const std::string& path, Mesh &out);

}
