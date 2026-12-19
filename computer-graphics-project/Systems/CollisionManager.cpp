#include "CollisionManager.h"
#include <algorithm>
#include <cmath>

CollisionManager::CollisionManager() = default;
void CollisionManager::Init()
{
    circles.clear();
    boxes.clear();
}

void CollisionManager::Update(float) {}
void CollisionManager::Draw() {}

void CollisionManager::AddCircle(float x, float z, float radius, float baseY, float topY)
{
    if (radius > 0.0f)
    {
        circles.push_back({ x, z, radius, baseY, topY });
    }
}

void CollisionManager::AddBox(float x, float z, float halfX, float halfZ,
    float baseY, float topY)
{
    if (halfX > 0.0f && halfZ > 0.0f)
    {
        boxes.push_back({ x, z, halfX, halfZ, baseY, topY });
    }
}

bool CollisionManager::IsPositionFree(float x, float z, float actorRadius, float actorY) const
{
    const float actorBottom = actorY - 2.0f;
    const float actorTop = actorY + 0.25f;

    for (size_t i = 0; i < circles.size(); ++i)
    {
        const CollisionCircle& obstacle = circles[i];
        const float dx = x - obstacle.x;
        const float dz = z - obstacle.z;
        const float allowedDistance = obstacle.radius + actorRadius;

        const bool overlapsHorizontally =
            (dx * dx + dz * dz) < (allowedDistance * allowedDistance);
        const bool overlapsVertically =
            actorBottom < obstacle.topY && actorTop > obstacle.baseY;

        if (overlapsHorizontally && overlapsVertically)
        {
            return false;
        }
    }

    for (size_t i = 0; i < boxes.size(); ++i)
    {
        const CollisionBox& obstacle = boxes[i];
        const float closestX = std::max(obstacle.x - obstacle.halfX,
            std::min(x, obstacle.x + obstacle.halfX));
        const float closestZ = std::max(obstacle.z - obstacle.halfZ,
            std::min(z, obstacle.z + obstacle.halfZ));
        const float dx = x - closestX;
        const float dz = z - closestZ;
        const bool overlapsHorizontally =
            (dx * dx + dz * dz) < (actorRadius * actorRadius);
        const bool overlapsVertically =
            actorBottom < obstacle.topY && actorTop > obstacle.baseY;

        if (overlapsHorizontally && overlapsVertically)
        {
            return false;
        }
    }

    return true;
}

float CollisionManager::GetLandingHeight(float x, float z, float actorRadius,
    float currentY, float nextY) const
{
    if (nextY >= currentY)
    {
        return -1.0f;
    }

    float landingHeight = -1.0f;
    for (size_t i = 0; i < circles.size(); ++i)
    {
        const CollisionCircle& obstacle = circles[i];
        const float dx = x - obstacle.x;
        const float dz = z - obstacle.z;
        const float allowedDistance = obstacle.radius + actorRadius;
        if ((dx * dx + dz * dz) >= (allowedDistance * allowedDistance))
        {
            continue;
        }

        const float obstacleLandingHeight = obstacle.topY + 2.0f;
        if (currentY >= obstacleLandingHeight && nextY <= obstacleLandingHeight &&
            obstacleLandingHeight > landingHeight)
        {
            landingHeight = obstacleLandingHeight;
        }
    }

    for (size_t i = 0; i < boxes.size(); ++i)
    {
        const CollisionBox& obstacle = boxes[i];
        const bool overlapsHorizontally =
            x >= obstacle.x - obstacle.halfX - actorRadius &&
            x <= obstacle.x + obstacle.halfX + actorRadius &&
            z >= obstacle.z - obstacle.halfZ - actorRadius &&
            z <= obstacle.z + obstacle.halfZ + actorRadius;
        if (!overlapsHorizontally)
        {
            continue;
        }

        const float obstacleLandingHeight = obstacle.topY + 2.0f;
        if (currentY >= obstacleLandingHeight && nextY <= obstacleLandingHeight &&
            obstacleLandingHeight > landingHeight)
        {
            landingHeight = obstacleLandingHeight;
        }
    }

    return landingHeight;
}

void CollisionManager::Clear()
{
    circles.clear();
    boxes.clear();
}


