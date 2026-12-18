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
    bool autoAnimate;

    CentralSquare();
    CentralSquare(float pRadius, float pLen, float pWidth);

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    void LoadTextures(const char* tileFile, const char* pathFile);
    void SetAutoAnimate(bool enabled);

private:
    GLTexture tileTex;
    GLTexture pathTex;
    bool texturesLoaded;

    std::vector<Rock> borderRocks;
    std::vector<Coral> borderCorals;
    std::vector<FountainBubble> bubbles;
    float animTime;
    bool updatedExternally;

    void InitDecorations();
    void InitBubbles();

    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz,
        float uScale = 1.0f, float vScale = 1.0f);
    void DrawRingWall(GLUquadric* q, float innerR, float outerR,
        float yBottom, float yTop, int slices);
    void DrawPlazaFloor(GLUquadric* q);
    void DrawEdgePillars();
    void DrawPathway(GLUquadric* q, float startDist, float length, float width,
        float markerR, float markerG, float markerB);
    void DrawAllPathways(GLUquadric* q);
    void DrawFountainOpaque(GLUquadric* q);
    void DrawFountainTransparent(GLUquadric* q);
};