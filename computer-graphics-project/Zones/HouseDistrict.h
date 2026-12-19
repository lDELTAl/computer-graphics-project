#pragma once
#include "../Core/Object3D.h"
#include "../Objects/House.h"
#include <vector>

class HouseDistrict : public Object3D
{
public:
    HouseDistrict();

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
    void OnInteraction() override;

    const std::vector<House>& GetHouses() const;

private:
    std::vector<House> houses;
};