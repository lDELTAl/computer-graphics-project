#pragma once
#include "Zone.h"

class CentralSquare : public Zone
{
public:
    CentralSquare();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


