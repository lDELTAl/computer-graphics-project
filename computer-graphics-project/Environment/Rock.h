#pragma once
#include "../Core/Object3D.h"

class Rock : public Object3D
{
public:
    Rock();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


