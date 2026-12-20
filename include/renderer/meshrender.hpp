# pragma once

#include "color.hpp"
#include "framebuffer.hpp"
#include "mesh.hpp"

namespace rf
{

struct View
{
    float yaw = 0.0f;
    float pitch = 0.0f;
    float dist = 3.5f;
    float f = 1.7f;
};

void drawWireframe(FrameBuffer& fb, const Mesh &mesh, const View& view, color c);
void drawSolid(FrameBuffer &fb, const Mesh &mesh, const View& view, color base);

}
