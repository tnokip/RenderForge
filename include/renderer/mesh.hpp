# pragma once
#include "vec3.hpp"
#include <vector>
#include <algorithm>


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

inline void centerAndScale(Mesh &m)
{
    if (m.vertices.empty()) return;

    vec3 lo = m.vertices[0];
    vec3 hi = m.vertices[0];
    for (const vec3 &v : m.vertices)
    {
        lo.x = std::min(lo.x, v.x);  hi.x = std::max(hi.x, v.x);
        lo.y = std::min(lo.y, v.y);  hi.y = std::max(hi.y, v.y);
        lo.z = std::min(lo.z, v.z);  hi.z = std::max(hi.z, v.z);
    }

    const vec3 centre = (lo + hi) * 0.5f;
    const vec3 size = hi - lo;
    const float extent = std::max({size.x, size.y, size.z});
    if (extent <= 0.0f) return;

    const float s = 2.0f / extent;
    for (vec3 &v : m.vertices) v = (v - centre) * s;
}

}
