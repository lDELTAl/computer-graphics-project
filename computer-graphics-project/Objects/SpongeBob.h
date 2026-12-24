#pragma once
#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

class SpongeBob : public Object3D
{
public:
    SpongeBob();
    SpongeBob(float px, float py, float pz);
    SpongeBob(const SpongeBob& other);
    SpongeBob& operator=(const SpongeBob& other);
    ~SpongeBob() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

private:
    GLUquadric* quadric;
    float animTime;
    GLTexture spongeTexture;
    bool textureLoaded;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
    void DrawBodyAndClothes();
    void DrawFace();
    void DrawArmsAndLegs();
};
