#include "Material.h"
#include "Ray.h"
#include "Random.h"


bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
    glm::vec3 direction = hit.normal + Random::OnUnitSphere();

    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = hit.normal;
    }

    scattered.m_origin = hit.point;
    scattered.m_direction = glm::normalize(direction);

    attenuation = m_albedo;

    return true;
}


bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
    glm::vec3 reflected = glm::reflect(glm::normalize(incident.m_direction), hit.normal);

    glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

    if (glm::dot(direction, direction) < 0.000001f)
    {
        direction = reflected;
    }

    scattered.m_origin = hit.point;
    scattered.m_direction = glm::normalize(direction);

    attenuation = m_albedo;

    return glm::dot(scattered.m_direction, hit.normal) > 0;
}