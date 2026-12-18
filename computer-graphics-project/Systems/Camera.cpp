#include "Camera.h"

#include <windows.h>
#include <gl.h>

Camera::Camera()
    : position{0.0f, 2.0f, 2.0f}, speed(6.0f)
{
}

void Camera::Init()
{
    position[0] = 0.0f;
    position[1] = 2.0f;
    position[2] = 2.0f;
    speed = 6.0f;
}

void Camera::Update(const bool keys[256], float deltaTime)
{
    const float distance = speed * deltaTime;

    if (keys['W']) position[2] -= distance;
    if (keys['S']) position[2] += distance;
    if (keys['A']) position[0] -= distance;
    if (keys['D']) position[0] += distance;

    // حدود مؤقتة لمشهد اختبار الصخور.
    if (position[0] < -30.0f) position[0] = -30.0f;
    if (position[0] >  30.0f) position[0] =  30.0f;
    if (position[2] < -38.0f) position[2] = -38.0f;
    if (position[2] >   8.0f) position[2] =   8.0f;
}

void Camera::ApplyView() const
{
    glTranslatef(-position[0], -position[1], -position[2]);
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


