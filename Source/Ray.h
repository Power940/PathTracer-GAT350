#pragma once

#include <glm/glm.hpp>
#include <ostream>


struct Ray
{
    glm::vec3 m_origin;
    glm::vec3 m_direction;

    Ray() = default;
    Ray(const glm::vec3& origin, const glm::vec3& direction) : m_origin(origin), m_direction(normalize(direction)) {}

    glm::vec3 at(float t) const { return m_origin + m_direction * t; }
    glm::vec3 operator*(float t) const { return m_origin + m_direction * t; }

    friend std::ostream& operator<<(std::ostream& os, const Ray& r)
    {
        os << "Origin: (" << r.m_origin.x << "," << r.m_origin.y << "," << r.m_origin.z << ") Direction: (" << r.m_direction.x << "," << r.m_direction.y << "," << r.m_direction.z << ")";
        return os;
    }
};

struct HitRecord
{
    glm::vec3 point;
    glm::vec3 normal;
    float t;

    std::shared_ptr<class Material> material;
};