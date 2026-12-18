#pragma once
#include "../Core/Object3D.h"

class Bubble : public Object3D
{
public:
    Bubble();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


