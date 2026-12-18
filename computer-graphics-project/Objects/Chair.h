#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

enum ChairStyle
{
    CHAIR_WOOD = 0,
    CHAIR_STOOL = 1,
    CHAIR_ARMCHAIR = 2
};

class Chair : public Object3D
{
public:
    int style;
    float seatWidth;
    float seatDepth;
    float seatHeight;
    float backHeight;
    float colorR, colorG, colorB;
    float cushionR, cushionG, cushionB;

    Chair();
    Chair(float px, float py, float pz,
        int chairStyle = CHAIR_WOOD,
        float sHeight = 0.62f);
    Chair(const Chair& other);
    Chair& operator=(const Chair& other);
    ~Chair() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    float GetCollisionRadius() const;

private:
    GLUquadric* quadric;

    void EnsureQuadric();
    void DrawWoodChair();
    void DrawStool();
    void DrawArmchair();
};