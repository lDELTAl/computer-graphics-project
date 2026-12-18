#pragma once
#include "../Core/Object3D.h"

class Boat : public Object3D
{
public:
    Boat();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


