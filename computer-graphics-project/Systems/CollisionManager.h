#pragma once
#include "../Core/Object3D.h"
#include <vector>

struct CollisionCircle
{
    float x;
    float z;
    float radius;
    float baseY;
    float topY;
};

struct CollisionBox
{
    float x;
    float z;
    float halfX;
    float halfZ;
    float baseY;
    float topY;
};

class CollisionManager : public Object3D
{
public:
    CollisionManager();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    void AddCircle(float x, float z, float radius, float baseY = 0.0f, float topY = 100.0f);
    void AddBox(float x, float z, float halfX, float halfZ,
        float baseY = 0.0f, float topY = 100.0f);
    bool IsPositionFree(float x, float z, float actorRadius, float actorY = 2.0f) const;
    float GetLandingHeight(float x, float z, float actorRadius,
        float currentY, float nextY) const;
    void Clear();

private:
    std::vector<CollisionCircle> circles;
    std::vector<CollisionBox> boxes;
};


