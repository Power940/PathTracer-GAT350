#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;
constexpr float ASPECT = static_cast<float>(WIDTH) / HEIGHT;
constexpr glm::vec3 White = glm::vec3(1.0f, 1.0f, 1.0f);
constexpr glm::vec3 SkyBlue = glm::vec3(0.5f, 0.7f, 1.0f);

glm::vec3 RayColor(const Ray& ray)
{
    float t = (ray.m_direction.y + 1) * 0.5;
    return glm::mix(White, SkyBlue, t);
}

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

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                glm::vec2 uv = glm::vec2((x + 0.5f) / WIDTH, 1 - ((y + 0.5f) / HEIGHT));
                Ray ray = cam.GetRay(uv);
                glm::vec3 color = RayColor(ray);
                framebuffer.SetPixel(x, y, color);
            }
        }

        framebuffer.Update();

        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}