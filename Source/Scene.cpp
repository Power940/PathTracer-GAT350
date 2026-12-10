#include "Scene.h"
#include "Ray.h"
#include "Camera.h"
#include "Framebuffer.h"
#include "Random.h"
#include "Material.h"
#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples, size_t depth)
{
    if (numSamples < 1) { return; }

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

                color += Trace(ray, depth);
            }

            glm::vec3 pixelColor = glm::vec3(color.r / numSamples, color.g / numSamples, color.b / numSamples);

            framebuffer.SetPixel(x, y, pixelColor);
        }

		std::cout << (static_cast<float>(y) / framebuffer.GetHeight()) * 100.0f << "%" << std::endl;
    }
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::Trace(const Ray& ray, size_t depth)
{
    if (depth == 0) return { 0.0f, 0.0f, 0.0f };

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

    if (hit)
    {
        glm::vec3 attenuation;
        Ray scatter;

        if (record.material->Scatter(ray, record, attenuation, scatter)) { return attenuation * Trace(scatter, depth - 1); }

        return record.material->GetEmission();
    }

    return GetSkyColor(ray);
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    float t = (ray.m_direction.y + 1.0f) * 0.5f;
    return glm::mix(m_skyBottom, m_skyTop, t);
}
