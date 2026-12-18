#pragma once
#include "../Core/Object3D.h"

class Table : public Object3D
{
public:
    Table();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


