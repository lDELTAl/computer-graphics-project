#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"
#include "Door.h"

enum HouseType
{
    HOUSE_PINEAPPLE = 0, // بيت سبونج بوب (أناناس)
    HOUSE_MOAI = 1, // بيت شفيق (تمثال موي)
    HOUSE_ROCK = 2  // بيت بسيط (صخرة)
};

class House : public Object3D
{
public:
    int type;
    Door frontDoor;

    House();
    House(float px, float py, float pz, int houseType = HOUSE_PINEAPPLE);
    House(const House& other);
    House& operator=(const House& other);
    ~House() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
    void OnInteraction() override;

    float GetCollisionRadius() const;

private:
    GLUquadric* quadric;
    GLTexture bodyTexture;
    bool bodyTextureLoaded;

    void EnsureQuadric();
    void DrawBox(float cx, float cy, float cz, float sx, float sy, float sz);
    void DrawPortholeWindow(float cx, float cy, float cz, float radius, float yawDeg);

    void DrawPineappleHouse();
    void DrawMoaiHouse();
    void DrawRockHouse();
};
