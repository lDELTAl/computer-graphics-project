#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"
#include <vector>

struct BubbleParticle
{
    float xOffset;
    float zOffset;
    float y;
    float radius;
    float speed;
    float swayAmp;
    float swayFreq;
    float swayPhase;
    float wobblePhase;
};

class Bubble : public Object3D
{
public:
    int bubbleCount;
    float spreadRadius;
    float riseHeight;
    float minRadius;
    float maxRadius;
    float baseAlpha;

    Bubble();
    Bubble(float px, float py, float pz,
        int count = 36, float spread = 32.0f, float height = 22.0f,
        float minR = 0.08f, float maxR = 0.28f);
    Bubble(const Bubble& other);
    Bubble& operator=(const Bubble& other);
    ~Bubble() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
    void OnInteraction() override;

    void SetAlpha(float alpha);

private:
    std::vector<BubbleParticle> bubbles;
    GLUquadric* quadric;
    bool initialized;
    float animTime;
    float burstTimer;

    void EnsureQuadric();
    void InitParticles();
    float ComputeFade(float yVal) const;
};