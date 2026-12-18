#pragma once
#include "Zone.h"

class JellyfishPark : public Zone
{
public:
    JellyfishPark();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


