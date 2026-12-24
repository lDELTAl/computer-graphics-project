#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

class Jellyfish : public Object3D
{
public:
    float bodyRadius;
    float colorR, colorG, colorB;
    float bobAmp;
    float bobSpeed;
    float phase;
    float driftRadius;

    Jellyfish();
    Jellyfish(float px, float py, float pz,
        float radius = 0.70f,
        float r = 0.96f, float g = 0.38f, float b = 0.86f,
        float ph = 0.0f,
        float drift = 0.6f);
    Jellyfish(const Jellyfish& other);
    Jellyfish& operator=(const Jellyfish& other);
    ~Jellyfish() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

private:
    GLUquadric* quadric;
    float animTime;
    float baseX;
    float baseY;
    float baseZ;

    void EnsureQuadric();
};