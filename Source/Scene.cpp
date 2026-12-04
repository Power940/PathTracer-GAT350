#include "Scene.h"
#include "Ray.h"
#include "Camera.h"
#include "Framebuffer.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
    HitRecord record;
    bool hit;
    float closestT;

    for (int y = 0; y < framebuffer.GetHeight(); y++)
    {
        for (int x = 0; x < framebuffer.GetWidth(); x++)
        {
            glm::vec2 uv = glm::vec2((x + 0.5f) / framebuffer.GetWidth(), 1 - ((y + 0.5f) / framebuffer.GetHeight()));
            Ray ray = camera.GetRay(uv);

            closestT = 1000.0f;
            hit = false;

            for (auto& object : m_objects)
            {
                if (object->Hit(ray, 0.0f, closestT, record))
                {
                    closestT = record.t;
                    hit = true;
                }

                framebuffer.SetPixel(x, y, hit ? record.color : GetSkyColor(ray));
            }
        }
    }
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
    m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
    float t = (ray.m_direction.y + 1.0f) * 0.5f;
    return glm::mix(m_skyBottom, m_skyTop, t);
}
