#pragma once

#include <memory>

namespace rf
{
const int WIDTH = 800;
const int HEIGHT = 600;

struct InputState
{
    float dx = 0.0f;
    float dy = 0.0f;
    float wheel = 0.0f;
    bool toggleWire = false;
};

class Window
{
    public:
        virtual bool create(int width, int height, const char* title) = 0;
        
        virtual void pollEvents() = 0;
        virtual bool shouldClose() const = 0;
        virtual const InputState& input() const = 0;

        virtual void* nativeHandle() = 0;
        virtual ~Window () = default;
};

std::unique_ptr<Window> createWindow();

}
