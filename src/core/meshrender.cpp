#include "../../include/renderer/meshrender.hpp"
#include "../../include/renderer/line.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

namespace rf
{

namespace
{

struct ScreenPt
{
    float x, y;
    float invz; 
    bool ok; 
};

std::vector<vec3> toCameraSpace(const Mesh &mesh, const View &view)
{
    std::vector<vec3> out;
    out.reserve(mesh.vertices.size());
    for (const vec3 &p : mesh.vertices)
    {
        vec3 v = rotateX(rotateY(p, view.yaw), view.pitch);
        v.z -= view.dist;
        out.push_back(v);
    }
    return out;
}

ScreenPt project(const vec3 &p, const FrameBuffer &fb, float f)
{
    const float d = -p.z;
    if (d < 0.05f) return {0.0f, 0.0f, 0.0f, false};

    const float scale = f / d * (fb.height() * 0.5f);
    return {
        fb.width()  * 0.5f + p.x * scale,
        fb.height() * 0.5f - p.y * scale,
        1.0f / d,
        true
    };
}

std::vector<ScreenPt> projectAll(const std::vector<vec3> &cam, const FrameBuffer &fb, float f)
{
    std::vector<ScreenPt> out;
    out.reserve(cam.size());
    for (const vec3 &p : cam) out.push_back(project(p, fb, f));
    return out;
}

float edge(const ScreenPt &a, const ScreenPt &b, float px, float py)
{
    return (b.x - a.x) * (py - a.y) - (b.y - a.y) * (px - a.x);
}

void fillTriangle(FrameBuffer &fb, const ScreenPt &p0, const ScreenPt &p1, const ScreenPt &p2, color col)
{
    const float area = edge(p0, p1, p2.x, p2.y);
    if (area == 0.0f) return;

    const int minX = std::max(0, static_cast<int>(std::floor(std::min({p0.x, p1.x, p2.x}))));
    const int maxX = std::min(fb.width() - 1, static_cast<int>(std::ceil(std::max({p0.x, p1.x, p2.x}))));
    const int minY = std::max(0, static_cast<int>(std::floor(std::min({p0.y, p1.y, p2.y}))));
    const int maxY = std::min(fb.height() - 1, static_cast<int>(std::ceil(std::max({p0.y, p1.y, p2.y}))));

    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            const float px = x + 0.5f;
            const float py = y + 0.5f;

            const float b0 = edge(p1, p2, px, py) / area;
            const float b1 = edge(p2, p0, px, py) / area;
            const float b2 = edge(p0, p1, px, py) / area;

            if (b0 < 0.0f || b1 < 0.0f || b2 < 0.0f) continue;   // outside

            const float invz = b0 * p0.invz + b1 * p1.invz + b2 * p2.invz;
            if (fb.depthTest(x, y, invz))
                fb.setPixel(x, y, col);
        }
    }
}

}   

void drawWireframe(FrameBuffer &fb, const Mesh &mesh, const View &view, color c)
{
    const std::vector<vec3> cam = toCameraSpace(mesh, view);
    const std::vector<ScreenPt> scr = projectAll(cam, fb, view.f);

    auto line = [&](const ScreenPt &p, const ScreenPt &q)
    {
        drawline(fb, std::lround(p.x), std::lround(p.y),
                     std::lround(q.x), std::lround(q.y), c);
    };

    for (const Face &f : mesh.faces)
    {
        const ScreenPt &a = scr[f.a];
        const ScreenPt &b = scr[f.b];
        const ScreenPt &d = scr[f.c];
        if (!a.ok || !b.ok || !d.ok) continue;

        line(a, b);
        line(b, d);
        line(d, a);
    }
}

void drawSolid(FrameBuffer &fb, const Mesh &mesh, const View &view, color base)
{
    const std::vector<vec3> cam = toCameraSpace(mesh, view);
    const std::vector<ScreenPt> scr = projectAll(cam, fb, view.f);

    // light direction in camera space: from the surface towards the light
    const vec3 light = vec3{-0.4f, 0.6f, 0.7f}.normalized();

    for (const Face &f : mesh.faces)
    {
        const ScreenPt &a = scr[f.a];
        const ScreenPt &b = scr[f.b];
        const ScreenPt &d = scr[f.c];
        if (!a.ok || !b.ok || !d.ok) continue;

        const vec3 &v0 = cam[f.a];
        const vec3 &v1 = cam[f.b];
        const vec3 &v2 = cam[f.c];

        const vec3 n = crossp(v1 - v0, v2 - v0).normalized();

        if (dotp(n, v0) >= 0.0f) continue;

        const float shade = 0.15f + 0.85f * std::max(0.0f, dotp(n, light));
        const color col{
            static_cast<uint8_t>(base.r * shade),
            static_cast<uint8_t>(base.g * shade),
            static_cast<uint8_t>(base.b * shade),
            255
        };

        fillTriangle(fb, a, b, d, col);
    }
}

}
