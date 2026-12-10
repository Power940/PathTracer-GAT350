#pragma once

#include <glm/glm.hpp>


class Material
{
public:
	Material() = default;
	Material(const glm::vec3& albedo) : m_albedo(albedo) { }
	virtual ~Material() = default;

	virtual bool Scatter(const struct Ray& incident, const struct HitRecord& hit, glm::vec3& attenuation, struct Ray& scattered) const = 0;

	const glm::vec3& GetAlbedo() const { return m_albedo; }
	virtual glm::vec3 GetEmission() const { return glm::vec3{ 0, 0, 0 }; }

protected:
	glm::vec3 m_albedo = glm::vec3(0, 0, 0);
};



class Lambertian : public Material
{
public:
	Lambertian(const glm::vec3& albedo) : Material(albedo) { }

	bool Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const override;
};



class Metal : public Material
{
public:
	Metal(const glm::vec3& albedo, float fuzz) : Material(albedo), m_fuzz(glm::clamp(fuzz, 0.0f, 1.0f)) { }

	bool Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const override;

private:
	float m_fuzz{ 0.0f };
};