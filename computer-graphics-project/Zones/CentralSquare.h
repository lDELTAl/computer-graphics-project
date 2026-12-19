#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"
#include "../Environment/Rock.h"
#include "../Environment/Coral.h"
#include <vector>

struct FountainBubble
{
    float xOffset;
    float zOffset;
    float height;
    float radius;
    float speed;
    float swayAmp;
    float swayPhase;
};

class CentralSquare : public Object3D
{
public:
    float plazaRadius;
    float pathLength;
    float pathWidth;

    CentralSquare();
    CentralSquare(float pRadius, float pLen, float pWidth);
    CentralSquare(const CentralSquare& other);
    CentralSquare& operator=(const CentralSquare& other);
    ~CentralSquare() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    void LoadTextures(const char* tileFile, const char* pathFile);

    // دوال مساعدة للربط مع CollisionManager
    float GetPlazaRadius() const;
    float GetFountainCollisionRadius() const;
    const std::vector<Rock>& GetBorderRocks() const;
    const std::vector<Coral>& GetBorderCorals() const;
    bool IsPointBlocked(float px, float pz, float playerRadius = 0.6f) const;

private:
    GLTexture tileTex;
    GLTexture pathTex;
    GLTexture edgeTex;
    GLTexture fountainTex;
    GLTexture waterTex;
    bool texturesLoaded;
    GLUquadric* quadric;

    std::vector<Rock> borderRocks;
    std::vector<Coral> borderCorals;
    std::vector<FountainBubble> bubbles;
    float animTime;

    void EnsureQuadric();
    void InitDecorations();
    void InitBubbles();

    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz,
        float uScale = 1.0f, float vScale = 1.0f);
    void DrawRingWall(float innerR, float outerR, float yBottom, float yTop, int slices);
    void DrawPlazaFloor();
    void DrawEdgePillars();
    void DrawPathway(float startDist, float length, float width,
        float markerR, float markerG, float markerB);
    void DrawAllPathways();
    void DrawFountainOpaque();
    void DrawTexturedWaterDisk(float y, float radius, int slices);
    void DrawFountainTransparent();
};
