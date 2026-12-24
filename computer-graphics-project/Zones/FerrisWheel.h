#pragma once
#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

class FerrisWheel : public Object3D
{
public:
    FerrisWheel();
    FerrisWheel(const FerrisWheel& other);
    FerrisWheel& operator=(const FerrisWheel& other);
    ~FerrisWheel() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    void ToggleSpin();
    void SetSpinning(bool spin);
    bool IsSpinning() const;

private:
    GLUquadric* quadric;
    float animTime;
    float wheelAngle;
    bool spinning;
    GLTexture concreteTexture;
    GLTexture metalTexture;
    bool texturesLoaded;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
    void DrawSupportFrame();
    void DrawWheelAndGondolas();
};
