#pragma once
#include "../Core/Object3D.h"

class House : public Object3D
{
public:
    House();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


