#pragma once
#include "../Core/Object3D.h"

class LightManager : public Object3D
{
public:
    LightManager();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


