#pragma once
#include "../Core/Object3D.h"

class Door : public Object3D
{
public:
    Door();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


