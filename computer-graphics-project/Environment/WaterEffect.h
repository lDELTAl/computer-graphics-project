#pragma once
#include "../Core/Object3D.h"

class WaterEffect : public Object3D
{
public:
    WaterEffect();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


