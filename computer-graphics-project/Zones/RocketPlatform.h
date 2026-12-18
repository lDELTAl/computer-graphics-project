#pragma once
#include "Zone.h"

class RocketPlatform : public Zone
{
public:
    RocketPlatform();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


