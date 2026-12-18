#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

enum DoorStyle
{
    DOOR_PORTHOLE = 0,
    DOOR_DOUBLE = 1
};

class Door : public Object3D
{
public:
    int style;
    float width;
    float height;
    float thickness;
    bool isOpen;
    float openAngle;
    float targetAngle;
    float openSpeed;
    float colorR, colorG, colorB;
    float frameR, frameG, frameB;

    Door();
    Door(float px, float py, float pz,
        int doorStyle = DOOR_PORTHOLE,
        float w = 1.6f, float h = 2.6f, float t = 0.14f);
    Door(const Door& other);
    Door& operator=(const Door& other);
    ~Door() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
    void OnInteraction() override;

    void SetOpen(bool open);
    bool IsOpen() const;
    bool IsBlockingPoint(float px, float pz, float playerRadius = 0.5f) const;

private:
    GLUquadric* quadric;

    void EnsureQuadric();
    void DrawFrame();
    void DrawPortholeLeaf();
    void DrawDoubleLeaves();
};