#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

class SeaFloor : public Object3D
{
public:
    float width;
    float depth;
    float tileStep;
    float texRepeatPerTile;

    SeaFloor();
    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    void LoadTexture(const char* filename);
    static float GetHeight(float px, float pz);
    static void ComputeNormal(float px, float pz, float& nx, float& ny, float& nz);

private:
    GLTexture sandTex;
    bool textureLoaded;
};