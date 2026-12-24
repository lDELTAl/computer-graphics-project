#include "Jellyfish.h"
#include <cmath>

static const float JF_PI = 3.14159265f;

Jellyfish::Jellyfish()
    : bodyRadius(0.70f),
    colorR(0.96f), colorG(0.38f), colorB(0.86f),
    bobAmp(0.65f), bobSpeed(1.6f), phase(0.0f), driftRadius(0.6f),
    quadric(nullptr), animTime(0.0f), baseX(0.0f), baseY(4.5f), baseZ(0.0f)
{
}

Jellyfish::Jellyfish(float px, float py, float pz, float radius,
    float r, float g, float b, float ph, float drift)
    : bodyRadius(radius),
    colorR(r), colorG(g), colorB(b),
    bobAmp(0.65f), bobSpeed(1.6f), phase(ph), driftRadius(drift),
    quadric(nullptr), animTime(0.0f), baseX(px), baseY(py), baseZ(pz)
{
    SetPosition(px, py, pz);
}

Jellyfish::Jellyfish(const Jellyfish& other)
    : Object3D(other),
    bodyRadius(other.bodyRadius),
    colorR(other.colorR), colorG(other.colorG), colorB(other.colorB),
    bobAmp(other.bobAmp), bobSpeed(other.bobSpeed), phase(other.phase),
    driftRadius(other.driftRadius),
    quadric(nullptr), animTime(other.animTime),
    baseX(other.baseX), baseY(other.baseY), baseZ(other.baseZ)
{
}

Jellyfish& Jellyfish::operator=(const Jellyfish& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        bodyRadius = other.bodyRadius;
        colorR = other.colorR; colorG = other.colorG; colorB = other.colorB;
        bobAmp = other.bobAmp; bobSpeed = other.bobSpeed; phase = other.phase;
        driftRadius = other.driftRadius;
        animTime = other.animTime;
        baseX = other.baseX; baseY = other.baseY; baseZ = other.baseZ;
    }
    return *this;
}

Jellyfish::~Jellyfish()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Jellyfish::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Jellyfish::Init()
{
    EnsureQuadric();
    baseX = position[0];
    baseY = position[1];
    baseZ = position[2];
}

void Jellyfish::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    animTime += deltaTime;
    position[0] = baseX + driftRadius * sinf(animTime * 0.45f + phase);
    position[1] = baseY + bobAmp * sinf(animTime * bobSpeed + phase);
    position[2] = baseZ + driftRadius * cosf(animTime * 0.38f + phase);
}

void Jellyfish::Draw()
{
    if (!visible) return;
    EnsureQuadric();
    if (quadric == nullptr) return;

    float pulse = 0.5f + 0.5f * sinf(animTime * bobSpeed * 2.0f + phase);
    float squashY = 0.70f + 0.22f * pulse;
    float spreadXZ = 1.12f - 0.16f * pulse;

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat amb[] = { colorR * 0.45f, colorG * 0.45f, colorB * 0.45f, 0.78f };
    GLfloat diff[] = { colorR, colorG, colorB, 0.78f };
    GLfloat emit[] = { colorR * 0.48f, colorG * 0.48f, colorB * 0.48f, 0.75f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
    glColor4f(colorR, colorG, colorB, 0.78f);

    // جسم القنديل (مظلّة نابضة)
    glPushMatrix();
    glScalef(spreadXZ, squashY, spreadXZ);
    gluSphere(quadric, bodyRadius, 16, 12);
    glPopMatrix();

    // المجسات الثمانية المتموّجة للأسفل
    const int tentacles = 8;
    for (int i = 0; i < tentacles; i++) {
        float a = (2.0f * JF_PI) * ((float)i / tentacles);
        float tx = bodyRadius * 0.52f * cosf(a);
        float tz = bodyRadius * 0.52f * sinf(a);
        float sway = 16.0f * sinf(animTime * 2.5f + phase + (float)i * 0.85f);

        glPushMatrix();
        glTranslatef(tx, -bodyRadius * 0.10f, tz);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(sway, 0.0f, 1.0f, 0.0f);
        gluCylinder(quadric, bodyRadius * 0.065f, bodyRadius * 0.018f, bodyRadius * 2.25f, 6, 1);
        glPopMatrix();
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glPopMatrix();
    glPopAttrib();
}