#include "Camera.h"

#include <windows.h>
#include <gl.h>
#include <cmath>
#include "CollisionManager.h"

Camera::Camera()
    : position{0.0f, 2.0f, 7.0f}, speed(6.0f), yaw(0.0f), pitch(0.0f), collisionManager(nullptr)
{
}

void Camera::Init()
{
    position[0] = 0.0f;
    position[1] = 2.0f;
    position[2] = 7.0f;
    speed = 6.0f;
    yaw = 0.0f;
    pitch = 0.0f;
}

void Camera::Update(const bool keys[256], float deltaTime)
{
    const float verticalDistance = speed * deltaTime;
    const float horizontalSpeed = keys[VK_SHIFT] ? speed * 2.0f : speed;
    const float distance = horizontalSpeed * deltaTime;
    const float radians = yaw * 3.1415926535f / 180.0f;
    // At yaw=0 the camera looks toward -Z. These vectors rotate with it.
    const float forwardX = -std::sin(radians);
    const float forwardZ = -std::cos(radians);
    const float rightX = std::cos(radians);
    const float rightZ = -std::sin(radians);

    float nextY = position[1];
    if (keys[VK_SPACE]) nextY += verticalDistance;
    if (keys[VK_CONTROL]) nextY -= verticalDistance;

    float nextX = position[0];
    float nextZ = position[2];

    if (keys['W'])
    {
        nextX += forwardX * distance;
        nextZ += forwardZ * distance;
    }
    if (keys['S'])
    {
        nextX -= forwardX * distance;
        nextZ -= forwardZ * distance;
    }
    if (keys['A'])
    {
        nextX -= rightX * distance;
        nextZ -= rightZ * distance;
    }
    if (keys['D'])
    {
        nextX += rightX * distance;
        nextZ += rightZ * distance;
    }

    const float actorRadius = 0.65f;
    if (collisionManager == nullptr ||
        collisionManager->IsPositionFree(nextX, nextZ, actorRadius, nextY))
    {
        position[0] = nextX;
        position[2] = nextZ;
    }
    else
    {
        // Allow sliding along an obstacle instead of stopping both axes.
        if (collisionManager->IsPositionFree(nextX, position[2], actorRadius, nextY))
        {
            position[0] = nextX;
        }
        if (collisionManager->IsPositionFree(position[0], nextZ, actorRadius, nextY))
        {
            position[2] = nextZ;
        }
    }

    // Vertical flight is independent from the camera pitch. When descending,
    // stop on top of an obstacle instead of passing through it.
    if (collisionManager != nullptr)
    {
        const float landingHeight = collisionManager->GetLandingHeight(
            position[0], position[2], actorRadius, position[1], nextY);
        if (landingHeight >= 0.0f)
        {
            nextY = landingHeight;
        }
    }
    position[1] = nextY;

    // حدود واسعة للعالم حتى تتسع للمناطق الأربع والعناصر الجديدة.
    if (position[0] < -80.0f) position[0] = -80.0f;
    if (position[0] >  80.0f) position[0] =  80.0f;
    if (position[2] < -80.0f) position[2] = -80.0f;
    if (position[2] >  80.0f) position[2] =  80.0f;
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

void Camera::SetCollisionManager(const CollisionManager* manager)
{
    collisionManager = manager;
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


