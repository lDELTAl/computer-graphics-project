#pragma once
#include "../Core/Object3D.h"

class Zone : public Object3D
{
public:
    Zone();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


