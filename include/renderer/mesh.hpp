# pragma once
#include "vec3.hpp"
#include <vector>


namespace rf
{

struct Face
{
    int a, b, c;
};

struct Mesh
{
    std::vector<vec3> vertices;
    std::vector<Face> faces;

};

}
