#pragma once
#include "../Core/Object3D.h"

class Camera : public Object3D
{
public:
    Camera();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


