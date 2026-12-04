#include "Triangle.h"
#include "Intersection.h"

bool Triangle::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t;
    if (!Intersection::RayPlane(ray, m_v1, m_normal, tMin, tMax, t))
    {
        return false;
    }
    if (!Intersection::RayTriangle(ray, m_v1, m_v2, m_v3, tMin, tMax, t))
    {
        return false;
    }

    hit.t = t;
    hit.point = ray.at(t);
    hit.normal = m_normal;
    hit.color = m_color;

    return true;
}
