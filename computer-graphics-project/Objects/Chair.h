#pragma once
#include "../Core/Object3D.h"

class Chair : public Object3D
{
public:
    Chair();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


