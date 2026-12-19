#pragma once
#include "color.hpp"
#include "framebuffer.hpp"

namespace rf
{

    void drawline(FrameBuffer &fb, int x0, int y0, int x1, int y1, color c);

}


