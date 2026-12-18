#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

enum CoralType
{
    CORAL_BRANCH = 0,
    CORAL_TUBE = 1,
    CORAL_BRAIN = 2,
    CORAL_FAN = 3
};

class Coral : public Object3D
{
public:
    int coralType;
    float size;
    float colorR, colorG, colorB;
    int seed;

    Coral();
    Coral(float px, float py, float pz,
        float s, int type = CORAL_BRANCH,
        float r = 1.0f, float g = 0.35f, float b = 0.55f,
        int sd = 1);
    Coral(const Coral& other);
    Coral& operator=(const Coral& other);
    ~Coral() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

private:
    GLUquadric* quadric;

    void EnsureQuadric();
    void DrawBranchRecursive(float length, float radius, int depth, float angleSeed);
    void DrawTubeCluster();
    void DrawBrainCoral();
    void DrawFanCoral();
};