#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

enum RockShape
{
    ROCK_BOULDER = 0,
    ROCK_FLAT = 1,
    ROCK_ARCH = 2,
    ROCK_PILLAR = 3
};

class Rock : public Object3D
{
public:
    int shapeType;
    float baseRadius;
    float height;
    float colorR, colorG, colorB;
    int seed;

    Rock();
    Rock(float px, float py, float pz,
        float radius, float h,
        int type = ROCK_BOULDER,
        float r = 0.48f, float g = 0.50f, float b = 0.54f,
        int s = 1);

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    void LoadTexture(const char* filename);
    float GetCollisionRadius() const;

private:
    GLTexture rockTex;
    bool textureLoaded;

    void DrawBoulder();
    void DrawFlatSlab();
    void DrawArch();
    void DrawPillar();
};