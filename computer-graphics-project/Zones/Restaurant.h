#pragma once
#include "Zone.h"

class Restaurant : public Zone
{
public:
    Restaurant();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


