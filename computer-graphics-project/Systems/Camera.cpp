#include "Camera.h"

#include <windows.h>
#include <gl.h>
#include <cmath>

Camera::Camera()
    : position{0.0f, 2.0f, 2.0f}, speed(6.0f), yaw(0.0f), pitch(0.0f)
{
}

void Camera::Init()
{
    position[0] = 0.0f;
    position[1] = 2.0f;
    position[2] = 2.0f;
    speed = 6.0f;
    yaw = 0.0f;
    pitch = 0.0f;
}

void Camera::Update(const bool keys[256], float deltaTime)
{
    const float distance = speed * deltaTime;
    const float radians = yaw * 3.1415926535f / 180.0f;
    // At yaw=0 the camera looks toward -Z. These vectors rotate with it.
    const float forwardX = -std::sin(radians);
    const float forwardZ = -std::cos(radians);
    const float rightX = std::cos(radians);
    const float rightZ = -std::sin(radians);

    if (keys['W'])
    {
        position[0] += forwardX * distance;
        position[2] += forwardZ * distance;
    }
    if (keys['S'])
    {
        position[0] -= forwardX * distance;
        position[2] -= forwardZ * distance;
    }
    if (keys['A'])
    {
        position[0] -= rightX * distance;
        position[2] -= rightZ * distance;
    }
    if (keys['D'])
    {
        position[0] += rightX * distance;
        position[2] += rightZ * distance;
    }

    // Vertical flight is independent from the camera pitch. WASD above stays
    // horizontal, even while looking up or down.
    if (keys[VK_SPACE]) position[1] += distance;
    if (keys[VK_CONTROL]) position[1] -= distance;

    // حدود مؤقتة لمشهد اختبار الصخور.
    if (position[0] < -30.0f) position[0] = -30.0f;
    if (position[0] >  30.0f) position[0] =  30.0f;
    if (position[2] < -38.0f) position[2] = -38.0f;
    if (position[2] >   8.0f) position[2] =   8.0f;
    // Do not descend below the initial camera height.
    if (position[1] < 2.0f) position[1] = 2.0f;
}

void Camera::ApplyView() const
{
    glRotatef(-pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(-yaw, 0.0f, 1.0f, 0.0f);
    glTranslatef(-position[0], -position[1], -position[2]);
}

void Camera::Rotate(float yawDelta, float pitchDelta)
{
    yaw += yawDelta;
    pitch += pitchDelta;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
}

void Camera::SetPosition(float x, float y, float z)
{
    position[0] = x;
    position[1] = y;
    position[2] = z;
}

const float* Camera::GetPosition() const
{
    return position;
}


