#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <memory>
#include "Object.h"

class Scene
{
public:
	Scene() = default;

	void Render(class Framebuffer& framebuffer, class Camera& camera, size_t numSamples = 1, size_t depth = 1);
	void AddObject(std::unique_ptr<Object> object);

private:
	glm::vec3 Trace(const Ray& ray, size_t depth);
	glm::vec3 GetSkyColor(const struct Ray& ray) const;

private:
	std::vector<std::unique_ptr<Object>> m_objects;
	glm::vec3 m_skyTop = glm::vec3(0.5f, 0.0f, 0.9f);
	glm::vec3 m_skyBottom = glm::vec3(0.1f, 0.0f, 0.7f);
};