#pragma once
#include "../Core/Object3D.h"

class TextureManager : public Object3D
{
public:
    TextureManager();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


