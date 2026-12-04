#pragma once

#include "Object.h"


class Triangle : public Object
{
public:
	Triangle(const glm::vec3& position, glm::vec3 v1, glm::vec3 v2, glm::vec3 v3, const glm::vec3& color) : Object(position, color), m_v1(v1), m_v2(v2), m_v3(v3)
	{
		m_normal = normalize(glm::cross(m_v1 - m_v2, m_v3 - m_v2));
	}

	bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
	glm::vec3 m_v1 = glm::vec3(0), m_v2 = glm::vec3(0), m_v3 = glm::vec3(0);
	glm::vec3 m_normal;
};
