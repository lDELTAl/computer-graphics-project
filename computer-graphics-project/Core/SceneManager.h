#pragma once
#include <vector>
#include "../Environment/SeaFloor.h"
#include "../Environment/Rock.h"
#include "../Environment/Coral.h"
#include "../Environment/Bubble.h"
#include "../Environment/WaterEffect.h"
#include "../Zones/CentralSquare.h"
#include "../Zones/HouseDistrict.h"
#include "../Zones/JellyfishPark.h"
#include "../Zones/SeaPort.h"
#include "../Zones/Restaurant.h"
#include "../Zones/RocketPlatform.h"
#include "../Zones/FerrisWheel.h"
#include "../Objects/SpongeBob.h"

class SceneManager
{
public:
    SceneManager();

    void Init();
    void Update(float deltaTime);
    void Draw();

    void LaunchRocket();
    void ResetRocket();
    void ToggleFerrisWheel();

    const CentralSquare& GetCentralSquare() const;
    const std::vector<Rock>& GetRocks() const;
    const std::vector<Coral>& GetCorals() const;

private:
    SeaFloor seaFloor;
    CentralSquare centralSquare;
    Bubble bubbles;
    WaterEffect waterEffect;
    HouseDistrict houseDistrict;
    JellyfishPark jellyfishPark;
    SeaPort seaPort;
    Restaurant restaurant;
    RocketPlatform rocketPlatform;
    FerrisWheel ferrisWheel;
    SpongeBob spongeBob;

    std::vector<Rock> rocks;
    std::vector<Coral> corals;

    void SetupLighting();
};