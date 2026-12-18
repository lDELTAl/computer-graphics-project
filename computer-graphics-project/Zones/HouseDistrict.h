#pragma once
#include "Zone.h"

class HouseDistrict : public Zone
{
public:
    HouseDistrict();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


