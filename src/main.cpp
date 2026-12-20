#include "../include/platform/window.hpp"
#include "../include/renderer/renderer.hpp"
#include "../include/renderer/triangle.hpp"
#include "../include/renderer/objloader.hpp"
#include <iostream>
#include <algorithm>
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

    if(!renderer->create(window))
    {
        return 2;
    }

    rf::Mesh mesh;
    if (!rf::loadOBJ("assets/cube.obj", mesh) || mesh.vertices.empty())
    {
        std::cerr << "failed to load assets/cube.obj\n";
        return 3;
    }

    std::cout << "vertices: " << mesh.vertices.size()
              << "  faces: " << mesh.faces.size() << '\n';

    rf::vec3 lo = mesh.vertices[0];
    rf::vec3 hi = mesh.vertices[0];
    for (const rf::vec3& v : mesh.vertices)
    {
        lo.x = std::min(lo.x, v.x);  hi.x = std::max(hi.x, v.x);
        lo.y = std::min(lo.y, v.y);  hi.y = std::max(hi.y, v.y);
        lo.z = std::min(lo.z, v.z);  hi.z = std::max(hi.z, v.z);
    }
    std::cout << "min " << lo << "  max " << hi << '\n';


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
