#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

class Restaurant : public Object3D
{
public:
    Restaurant();
    Restaurant(const Restaurant& other);
    Restaurant& operator=(const Restaurant& other);
    ~Restaurant() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

private:
    GLUquadric* quadric;
    float animTime;
    GLTexture woodTexture;
    GLTexture metalTexture;
    bool texturesLoaded;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
    void DrawExteriorWallsAndRoof();
    void DrawFrontSignAndFlags();
    void DrawWindowsAndDoors();
    void DrawInterior();
    void DrawOutdoorPatio();
    void DrawTableAndStools(float cx, float cy, float cz, bool withUmbrella, float uR, float uG, float uB);
};
