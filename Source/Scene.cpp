#include "Scene.h"
#include "Ray.h"
#include "Camera.h"
#include "Framebuffer.h"
#include "Random.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
    if (numSamples < 1) { return; }
    HitRecord record;
    bool hit;
    float closestT;

    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            glm::vec3 color = glm::vec3(0.0f);

            for (size_t i = 0; i < numSamples; i++)
            {
                glm::vec2 offset = glm::vec2(Random::GetFloat(), Random::GetFloat());

                float u = (x + offset.x) / framebuffer.GetWidth();
                float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());
                Ray ray = camera.GetRay(glm::vec2(u, v));

                color += Trace(ray);
            }

            glm::vec3 pixelColor = glm::vec3(color.r / numSamples, color.g / numSamples, color.b / numSamples);

            framebuffer.SetPixel(x, y, pixelColor);
        }
    }
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::Trace(const Ray& ray)
{
    HitRecord record;
    bool hit = false;
    float closest = std::numeric_limits<float>::infinity();
    for (auto& object : m_objects)
    {
        if (object->Hit(ray, 0.01f, closest, record))
        {
            closest = record.t;
            hit = true;
        }
    }

    return (hit) ? record.color : GetSkyColor(ray);
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    float t = (ray.m_direction.y + 1.0f) * 0.5f;
    return glm::mix(m_skyBottom, m_skyTop, t);
}
