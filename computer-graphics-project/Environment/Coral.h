#pragma once
#include "../Core/Object3D.h"

class Coral : public Object3D
{
public:
    Coral();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


