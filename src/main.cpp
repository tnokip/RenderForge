#include "../include/platform/window.hpp"
#include "../include/renderer/renderer.hpp"
#include "../include/renderer/objloader.hpp"
#include "../include/renderer/meshrender.hpp"
#include <algorithm>
#include <iostream>
#include <memory>

int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "assets/cube.obj";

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
    if (!rf::loadOBJ(path, mesh) || mesh.vertices.empty())
    {
        std::cerr << "failed to load " << path << '\n';
        return 3;
    }
    rf::centerAndScale(mesh);
    std::cout << "loaded " << path << ": " << mesh.vertices.size()
              << " vertices, " << mesh.faces.size() << " triangles\n";

    rf::FrameBuffer* fb = renderer->getframebuffer();

    rf::View view;
    view.yaw = 0.5f;
    view.pitch = 0.3f;
    bool wire = false;

    while(!window->shouldClose())
    {
        window->pollEvents();
        const rf::InputState &in = window->input();

        view.yaw   += in.dx * 0.01f;
        view.pitch += in.dy * 0.01f;
        view.pitch  = std::clamp(view.pitch, -1.5f, 1.5f);
        view.dist   = std::clamp(view.dist - in.wheel * 0.3f, 2.0f, 20.0f);
        if (in.toggleWire) wire = !wire;

        renderer->clear(30, 30, 35, 255);

        if (wire) rf::drawWireframe(*fb, mesh, view, {230, 230, 230, 255});
        else      rf::drawSolid(*fb, mesh, view, {200, 200, 215, 255});

        renderer->present();
    }

    return 0;
}
