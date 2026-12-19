#include "../../include/renderer/line.hpp"
#include <cstdlib>

namespace rf
{

void drawline(FrameBuffer &fb, int x0, int y0, int x1, int y1, color c)
{

    const int dx = std::abs(x1-x0);
    const int dy = std::abs(y1-y0);
    const int sx = (x0 < x1) ? 1: -1;
    const int sy = (y0 < y1) ? 1: -1;
    int err = dx-dy;

    int x = x0, y = y0;
    while(true)
    {
        fb.setPixel(x,y,c);
        if(x == x1 && y == y1) break;

        const int e2 = 2 * err;
        if (e2 > -dy) 
        {
            err -= dy;
            x += sx;
        }

        if (e2 < dx) 
        {
            err += dx;
            y += sy;
        }

    }
}
}
