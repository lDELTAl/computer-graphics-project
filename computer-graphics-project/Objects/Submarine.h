#pragma once
#include "../Core/Object3D.h"

class Submarine : public Object3D
{
public:
    Submarine();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


