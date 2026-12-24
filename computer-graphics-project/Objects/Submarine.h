#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

class Submarine : public Object3D
{
public:
    Submarine();
    Submarine(float px, float py, float pz);
    Submarine(const Submarine& other);
    Submarine& operator=(const Submarine& other);
    ~Submarine() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

private:
    GLUquadric* quadric;
    float animTime;
    float baseY;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
};