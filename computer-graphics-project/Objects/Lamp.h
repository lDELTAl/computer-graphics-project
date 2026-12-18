#pragma once
#include "../Core/Object3D.h"

class Lamp : public Object3D
{
public:
    Lamp();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


