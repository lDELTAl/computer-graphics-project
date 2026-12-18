#pragma once
#include "../Core/Object3D.h"

class SeaFloor : public Object3D
{
public:
    SeaFloor();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


