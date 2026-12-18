#pragma once
#include "../Core/Object3D.h"

class Jellyfish : public Object3D
{
public:
    Jellyfish();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


