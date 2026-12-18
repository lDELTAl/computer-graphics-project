#pragma once
#include "../Core/Object3D.h"

class DisplayListManager : public Object3D
{
public:
    DisplayListManager();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


