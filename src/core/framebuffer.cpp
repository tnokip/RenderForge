#include "../../include/renderer/framebuffer.hpp"
#include <algorithm>
#include <cstdint>

namespace rf
{

    void FrameBuffer::clear(color color)
    {
        uint32_t fill = RGBA(color);
        std::fill(m_pixels.begin(), m_pixels.end(), fill);
        std::fill(m_depth.begin(), m_depth.end(), 0.0f);
    }

    void FrameBuffer::setPixel(int x, int y, color color)
    {
        if (x < 0 || x >= m_width || y < 0 || y >= m_height)return;
        m_pixels[y * m_width + x] = RGBA(color);

    }

    void FrameBuffer::blendPixel(int x, int y, color s)
    {
        if (x < 0 || x >= m_width || y < 0 || y >= m_height)return;
        
        uint32_t &d = m_pixels[y*m_width+x];

        uint32_t dr = d & 0xFF;
        uint32_t dg = (d>>8) & 0xFF;
        uint32_t db = (d>>16) & 0xFF;

        uint32_t a = s.a;
        uint32_t a_inv = 255 - a;

        uint32_t r = (a_inv*dr + a*s.r + 127) / 255;
        uint32_t g = (a_inv*dg + a*s.g + 127) / 255;
        uint32_t b = (a_inv*db + a*s.b + 127) / 255;

        d = (255u << 24) | (b << 16) | (g << 8) | r;



    }

    bool FrameBuffer::depthTest(int x, int y, float invz)
    {
        if(x < 0 || x > m_width || y < 0 || y > m_height)return false;

        float &d = m_depth[y*m_width+x];
        if(invz<d)return false;
        d = invz;
        return true;
    }

}
