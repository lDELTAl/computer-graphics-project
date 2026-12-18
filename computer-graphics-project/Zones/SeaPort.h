#pragma once
#include "Zone.h"

class SeaPort : public Zone
{
public:
    SeaPort();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
};


