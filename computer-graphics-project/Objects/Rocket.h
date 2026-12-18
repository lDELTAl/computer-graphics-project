#pragma once
#include "../Core/Object3D.h"

class Rocket : public Object3D
{
public:
    Rocket();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


