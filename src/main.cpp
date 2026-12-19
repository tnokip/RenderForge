#include "../include/platform/window.hpp"
#include "../include/renderer/renderer.hpp"
#include "../include/renderer/triangle.hpp"
#include <chrono>
#include <cmath>
#include <memory>

int main()
{
    std::unique_ptr<rf::Window> window = rf::createWindow();
    std::unique_ptr<rf::Renderer> renderer = rf::createRenderer();


    if(!window->create(rf::WIDTH,rf::HEIGHT,"RenderForge"))
    {
        return 1;
    }

    if(!renderer->create(window, nullptr ))
    {
        return 2;
    }

    rf::FrameBuffer* fb = renderer->getframebuffer();
    using clock = std::chrono::steady_clock;
    const auto starttime = clock::now();
    
    const float cx = 400.0f, cy = 300.0f;
    const float r = 100.0f;
    const float angle = 2.0944f;
    

    while(!window->shouldClose())
    {
        window->pollEvents();

        const float t = std::chrono::duration<float>(clock::now() - starttime).count();
        
        renderer->clear(255, 255, 255, 255); 


        rf::triangle moving{ 
            {cx + r*std::cos(t),            cy + r*std::sin(t + 1)},
            {cx + r*std::cos(t + angle),    cy + r*std::sin(t + 1 + angle)},
            {cx + r*std::cos(t + 2*angle),  cy + r*std::sin(t + 1 + 2*angle)}
        };

        rf::triangle moving2{ 
            {cx + r*std::cos(-t) - 50,          cy + r*std::sin(-t)-50},
            {cx + r*std::cos(-t + angle)-50,    cy + r*std::sin(-t + angle)-50},
            {cx + r*std::cos(-t + 2*angle)-50,  cy + r*std::sin(-t + 2*angle)-50}
        };

        moving.draw(*fb, {255 ,0 , 0, 255} );
        moving.fill(*fb,  {0 , 0 , 255 , 255} );
        moving2.fill(*fb,  {0 , 255 , 0 , 127} );

        renderer->present();
      
    }

    return 0;
}
