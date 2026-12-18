#pragma once
#include "../Core/Object3D.h"

class CollisionManager : public Object3D
{
public:
    CollisionManager();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


