# pragma once
#include "framebuffer.hpp"
#include "line.hpp" 
#include "color.hpp" 
#include <algorithm>
#include <cmath>
#include <utility>

namespace rf
{

class triangle 
{
    std::pair<float,float> a,b,c;

    public:
    triangle(
                std::pair<float,float> p1,
                std::pair<float,float> p2,
                std::pair<float,float> p3) :
            a{p1},
            b{p2},
            c{p3} {}

    void draw(FrameBuffer &fb,color mono) const
    {

        const auto line = [&](const std::pair<float,float> &p, const std::pair<float,float> &q)
        {
            drawline(fb, std::lround(p.first), std::lround(p.second),
                         std::lround(q.first), std::lround(q.second), mono);
        };

        line(a, b);
        line(b, c);
        line(c, a);

    }

    void fill(FrameBuffer &fb,color col) const
    {
        auto edge = [](const std::pair<float,float> &p, const std::pair<float,float> &q,
                        const float x, const float y)
        {
            return std::abs(p.first*(q.second-y)+q.first*(y-p.second)+x*(p.second-q.second));
        };

        const float area = edge(a, b, c.first, c.second);
        if (area == 0.0f) return;

        const int minX = static_cast<int>(std::floor(std::min({a.first, b.first, c.first})));
        const int maxX = static_cast<int>(std::ceil(std::max({a.first, b.first, c.first})));
        const int minY = static_cast<int>(std::floor(std::min({a.second, b.second, c.second})));
        const int maxY = static_cast<int>(std::ceil(std::max({a.second, b.second, c.second})));

        for (int y = minY; y <= maxY; ++y)
        {
            for (int x = minX; x <= maxX; ++x)
            {
                float w0 = edge(b, c, x, y);
                float w1 = edge(c, a, x, y);
                float w2 = edge(a, b, x, y);

                if ( (area + 0.5f) >= (std::floor(w0 + w1 + w2)))
                {
                    fb.blendPixel(x, y, col);
                }

            }
        }

    }


};

}
        
