#pragma once

#include <glm/glm.hpp>
#include "Ray.h"


class Object
{
public:
	Object(const glm::vec3& position, std::shared_ptr<class Material> material) : m_position(position), m_material(material) { }
	virtual ~Object() = default;

	virtual bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;

protected:
	glm::vec3 m_position = glm::vec3(0, 0, 0);
	glm::vec3 m_color = glm::vec3(1, 1, 1);
	std::shared_ptr<class Material> m_material;
};