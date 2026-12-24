#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"
#include "../Objects/Jellyfish.h"
#include "../Environment/Coral.h"
#include "../Environment/Rock.h"
#include <vector>

class JellyfishPark : public Object3D
{
public:
    float parkRadius;

    JellyfishPark();
    JellyfishPark(const JellyfishPark& other);
    JellyfishPark& operator=(const JellyfishPark& other);
    ~JellyfishPark() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

private:
    GLUquadric* quadric;
    float animTime;
    GLTexture grassTexture;
    bool grassTextureLoaded;
    std::vector<Jellyfish> jellies;
    std::vector<Coral> corals;
    std::vector<Rock> rocks;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
    void DrawParkGround();
    void DrawEntranceStairsAndSign();
    void DrawCurvedBoardwalk();
    void DrawCoralArch();
    void DrawGiantAnemone(float cx, float cz, float scaleF);
    void DrawMushroomCorals(float cx, float cz);
    void DrawSeaweedCluster(float cx, float cz, float height, int blades);
    void DrawBackRockArch(float cx, float cz);
};
