#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

class RocketPlatform : public Object3D
{
public:
    RocketPlatform();
    RocketPlatform(const RocketPlatform& other);
    RocketPlatform& operator=(const RocketPlatform& other);
    ~RocketPlatform() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    void Launch();
    void ResetRocket();
    bool IsLaunched() const;

private:
    GLUquadric* quadric;
    float animTime;
    GLTexture concreteTexture;
    GLTexture metalTexture;
    bool texturesLoaded;

    // حالة حركة الصاروخ
    bool launched;
    float rocketY;
    float rocketVelocity;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
    void DrawLaunchPad();
    void DrawGantryTower();
    void DrawRocket();
};
