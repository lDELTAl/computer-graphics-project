#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"
#include "../Objects/Submarine.h"

class SeaPort : public Object3D
{
public:
    SeaPort();
    SeaPort(const SeaPort& other);
    SeaPort& operator=(const SeaPort& other);
    ~SeaPort() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

private:
    GLUquadric* quadric;
    float animTime;
    Submarine submarine;
    GLTexture woodTexture;
    GLTexture metalTexture;
    GLTexture waterTexture;
    bool texturesLoaded;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
    void DrawWaterBasin();
    void DrawPierNetwork();
    void DrawBarrelBooth(float cx, float cz);
    void DrawCraneFrame(float cx, float cz);
    void DrawBuoy(float cx, float cz, float r, float g, float b, float phase);
};
