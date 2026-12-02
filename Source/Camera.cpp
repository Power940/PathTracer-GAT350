#include "Camera.h"
#include "Ray.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    return Ray(m_eye, m_lowerLeft + uv.x * m_horizontal + uv.y * m_vertical - m_eye);
}

void Camera::CalculateViewport()
{
    float height = 2.0f;
    float width = height * m_aspectRatio;

    m_horizontal = m_right * width;
    m_vertical = m_up * height;

    m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}