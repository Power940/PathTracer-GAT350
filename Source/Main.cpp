#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"

constexpr int WIDTH = 1280;
constexpr int HEIGHT = 720;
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

    std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ 1, 0, 0 });
    std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0, 1, 0 });
    std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0, 0, 1 });
    std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.2f);
    std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 1 });

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0, 0, -5 }, 1.0f, metal_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2, 0, -7 }, 2.0f, red_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2, 0, -3 }, 1.0f, blue_material));
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, white_material));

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

        scene.Render(framebuffer, cam, 50, 5);

        framebuffer.Update();

        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}