#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Triangle.h"

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;
constexpr float ASPECT = static_cast<float>(WIDTH) / HEIGHT;


int main(int argc, char* argv[])
{
    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera cam = Camera(ASPECT);
    Scene scene = Scene();

    scene.AddObject(std::make_unique<Sphere>(glm::vec3(0, 0, -5), 1.0f, glm::vec3(0, 0, 0)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(0, 1, -2), 0.1f, glm::vec3(0, 0, 1)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(4, 0, -6), 0.5f, glm::vec3(0, 1, 0)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(0, -3, -5), 2.0f, glm::vec3(0, 1, 1)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(1, 0, -2), 0.3f, glm::vec3(1, 0, 0)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(-3, 0, -5), 0.7f, glm::vec3(1, 0, 1)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(0, 5, -5), 0.6f, glm::vec3(1, 1, 0)));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3(5, 5, -5), 0.8f, glm::vec3(1, 1, 1)));
    scene.AddObject(std::make_unique<Plane>(glm::vec3(0, -5, 0), glm::vec3(0, 1, -0.2f), glm::vec3(0, 0, 0.5f)));

    bool quit = false;
    SDL_Event event;
    while (!quit)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                quit = true;
            }

            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                quit = true;
            }
        }

        if (quit)
        {
            break;
        }

        framebuffer.Clear();

        scene.Render(framebuffer, cam);

        framebuffer.Update();

        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}