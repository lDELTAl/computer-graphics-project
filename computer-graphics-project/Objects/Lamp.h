#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

enum LampStyle
{
    LAMP_STREET = 0,
    LAMP_TABLE = 1,
    LAMP_CEILING = 2
};

class Lamp : public Object3D
{
public:
    int style;
    bool isOn;
    float poleHeight;
    float colorR, colorG, colorB;
    float bodyR, bodyG, bodyB;
    int lightIndex; // -1: إشعاع بصري فقط | أو GL_LIGHT2..GL_LIGHT7

    Lamp();
    Lamp(float px, float py, float pz,
        int lampStyle = LAMP_STREET,
        float height = 4.2f,
        float r = 1.0f, float g = 0.88f, float b = 0.48f);
    Lamp(const Lamp& other);
    Lamp& operator=(const Lamp& other);
    ~Lamp() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;
    void OnInteraction() override;

    void SetOn(bool on);
    bool IsOn() const;
    void SetLightIndex(int glLightEnum);
    // استدعها خارج Draw() بعد camera.ApplyView() لتفعيل الضوء على الأجسام المجاورة
    void ApplyLight() const;
    float GetCollisionRadius() const;

private:
    GLUquadric* quadric;
    float animTime;

    void EnsureQuadric();
    void DrawStreetLamp(float pulse);
    void DrawTableLamp(float pulse);
    void DrawCeilingLamp(float pulse);
};