#pragma once
#include "../Core/Object3D.h"

class SoundManager : public Object3D
{
public:
    SoundManager();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


