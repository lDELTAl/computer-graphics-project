#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"
#include <vector>

struct LightRay
{
    float topX;
    float topZ;
    float topRadius;
    float bottomRadius;
    float tiltX;
    float tiltZ;
    float alpha;
    float phase;
};

struct WaterParticle
{
    float x;
    float y;
    float z;
    float speedX;
    float speedY;
    float speedZ;
    float phase;
};

class WaterEffect : public Object3D
{
public:
    float domeRadius;
    float surfaceHeight;
    float fogDensity;
    bool fogEnabled;
    bool raysEnabled;
    bool particlesEnabled;
    int moodMode; // 0: مشرق ضحل | 1: معتدل افتراضي | 2: عميق ضبابي

    WaterEffect();
    WaterEffect(float radius, float surfHeight);

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
    void OnInteraction() override;

    void ApplyFog();
    void DrawDome();
    void SetFogEnabled(bool enabled);
    bool IsFogEnabled() const;
    void SetFogDensity(float density);
    void SetRaysEnabled(bool enabled);
    void SetMood(int mode);

private:
    std::vector<LightRay> rays;
    std::vector<WaterParticle> particles;

    float fogColor[4];
    float domeTopColor[3];
    float domeMidColor[3];
    float domeBottomColor[3];
    float rayIntensity;

    bool initialized;
    float animTime;

    void InitRays();
    void InitParticles();
    void DrawWaterSurface();
    void DrawLightRays();
    void DrawParticles();
};