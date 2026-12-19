#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "CentralSquare.h"
#include <cmath>
#include <cstdio>

static const float SQ_PI = 3.14159265f;

CentralSquare::CentralSquare()
    : plazaRadius(12.0f), pathLength(30.0f), pathWidth(6.4f),
    texturesLoaded(false), quadric(nullptr), animTime(0.0f)
{
    InitDecorations();
    InitBubbles();
}

CentralSquare::CentralSquare(float pRadius, float pLen, float pWidth)
    : plazaRadius(pRadius), pathLength(pLen), pathWidth(pWidth),
    texturesLoaded(false), quadric(nullptr), animTime(0.0f)
{
    InitDecorations();
    InitBubbles();
}

CentralSquare::CentralSquare(const CentralSquare& other)
    : Object3D(other),
    plazaRadius(other.plazaRadius), pathLength(other.pathLength), pathWidth(other.pathWidth),
    tileTex(other.tileTex), pathTex(other.pathTex), edgeTex(other.edgeTex), fountainTex(other.fountainTex), waterTex(other.waterTex), texturesLoaded(other.texturesLoaded),
    quadric(nullptr), borderRocks(other.borderRocks), borderCorals(other.borderCorals),
    bubbles(other.bubbles), animTime(other.animTime)
{
}

CentralSquare& CentralSquare::operator=(const CentralSquare& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        plazaRadius = other.plazaRadius;
        pathLength = other.pathLength;
        pathWidth = other.pathWidth;
        tileTex = other.tileTex;
        pathTex = other.pathTex;
        edgeTex = other.edgeTex;
        fountainTex = other.fountainTex;
        waterTex = other.waterTex;
        texturesLoaded = other.texturesLoaded;
        borderRocks = other.borderRocks;
        borderCorals = other.borderCorals;
        bubbles = other.bubbles;
        animTime = other.animTime;
    }
    return *this;
}

CentralSquare::~CentralSquare()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void CentralSquare::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
            gluQuadricTexture(quadric, GL_TRUE);
        }
    }
}

void CentralSquare::Init()
{
    EnsureQuadric();
    LoadTextures("textures/092.bmp", "textures/088.bmp");
    for (size_t i = 0; i < borderRocks.size(); i++) {
        borderRocks[i].Init();
    }
    for (size_t i = 0; i < borderCorals.size(); i++) {
        borderCorals[i].Init();
    }
}

float CentralSquare::GetPlazaRadius() const { return plazaRadius; }

float CentralSquare::GetFountainCollisionRadius() const
{
    float maxXZ = (scale[0] > scale[2]) ? scale[0] : scale[2];
    return 3.55f * maxXZ;
}

const std::vector<Rock>& CentralSquare::GetBorderRocks() const { return borderRocks; }
const std::vector<Coral>& CentralSquare::GetBorderCorals() const { return borderCorals; }

bool CentralSquare::IsPointBlocked(float px, float pz, float playerRadius) const
{
    float lx = px - position[0];
    float lz = pz - position[2];

    // 1. النافورة في الوسط
    float fR = 3.55f + playerRadius;
    if (lx * lx + lz * lz < fR * fR) return true;

    // 2. الصخور حول الساحة
    for (size_t i = 0; i < borderRocks.size(); i++) {
        const float* rp = borderRocks[i].GetPosition();
        float dx = lx - rp[0];
        float dz = lz - rp[2];
        float r = borderRocks[i].GetCollisionRadius() + playerRadius;
        if (dx * dx + dz * dz < r * r) return true;
    }

    // 3. الأعمدة الثمانية على حافة الساحة
    float anglesDeg[8] = { 22.0f, 68.0f, 112.0f, 158.0f, 202.0f, 248.0f, 292.0f, 338.0f };
    float pR = 0.45f + playerRadius;
    for (int i = 0; i < 8; i++) {
        float rad = anglesDeg[i] * SQ_PI / 180.0f;
        float dx = lx - (plazaRadius + 0.1f) * cosf(rad);
        float dz = lz - (plazaRadius + 0.1f) * sinf(rad);
        if (dx * dx + dz * dz < pR * pR) return true;
    }

    return false;
}

void CentralSquare::InitDecorations()
{
    borderRocks.clear();
    borderCorals.clear();
    borderRocks.reserve(8);
    borderCorals.reserve(12);

    float cornerAngles[4] = { 45.0f, 135.0f, 225.0f, 315.0f };
    for (int i = 0; i < 4; i++) {
        float rad = cornerAngles[i] * SQ_PI / 180.0f;
        float radA = (cornerAngles[i] - 11.0f) * SQ_PI / 180.0f;
        float radB = (cornerAngles[i] + 11.0f) * SQ_PI / 180.0f;

        float rMain = plazaRadius - 1.55f;
        float rSide = plazaRadius - 1.35f;

        int rType = (i % 2 == 0) ? ROCK_FLAT : ROCK_BOULDER;
        borderRocks.push_back(Rock(rMain * cosf(rad), 0.08f, rMain * sinf(rad),
            1.10f, (i % 2 == 0) ? 0.55f : 0.95f,
            rType, 0.44f, 0.48f, 0.53f, i + 3));

        borderRocks.push_back(Rock(rSide * cosf(radA), 0.08f, rSide * sinf(radA),
            0.65f, 0.65f, ROCK_BOULDER,
            0.50f, 0.52f, 0.56f, i * 2 + 7));

        if (i == 0) {
            borderCorals.push_back(Coral(rMain * cosf(rad), 0.58f, rMain * sinf(rad), 0.85f, CORAL_BRANCH, 1.0f, 0.36f, 0.55f, 1));
            borderCorals.push_back(Coral(rSide * cosf(radB), 0.08f, rSide * sinf(radB), 0.72f, CORAL_TUBE, 1.0f, 0.58f, 0.14f, 2));
            borderCorals.push_back(Coral((rSide - 0.85f) * cosf(radA), 0.08f, (rSide - 0.85f) * sinf(radA), 0.60f, CORAL_BRAIN, 0.95f, 0.82f, 0.22f, 3));
        }
        else if (i == 1) {
            borderCorals.push_back(Coral(rMain * cosf(rad), 0.12f, rMain * sinf(rad), 0.88f, CORAL_FAN, 0.72f, 0.28f, 0.92f, 4));
            borderCorals.push_back(Coral(rSide * cosf(radB), 0.08f, rSide * sinf(radB), 0.70f, CORAL_BRAIN, 0.18f, 0.86f, 0.76f, 5));
            borderCorals.push_back(Coral((rSide - 0.90f) * cosf(radA), 0.08f, (rSide - 0.90f) * sinf(radA), 0.70f, CORAL_TUBE, 0.98f, 0.30f, 0.45f, 6));
        }
        else if (i == 2) {
            borderCorals.push_back(Coral(rMain * cosf(rad), 0.58f, rMain * sinf(rad), 0.85f, CORAL_BRANCH, 0.18f, 0.82f, 0.80f, 7));
            borderCorals.push_back(Coral(rSide * cosf(radB), 0.08f, rSide * sinf(radB), 0.72f, CORAL_FAN, 1.0f, 0.45f, 0.18f, 8));
            borderCorals.push_back(Coral((rSide - 0.85f) * cosf(radA), 0.08f, (rSide - 0.85f) * sinf(radA), 0.62f, CORAL_BRAIN, 0.90f, 0.25f, 0.55f, 9));
        }
        else {
            borderCorals.push_back(Coral(rMain * cosf(rad), 0.12f, rMain * sinf(rad), 0.82f, CORAL_TUBE, 0.76f, 0.30f, 0.95f, 10));
            borderCorals.push_back(Coral(rSide * cosf(radB), 0.08f, rSide * sinf(radB), 0.75f, CORAL_BRANCH, 0.95f, 0.78f, 0.18f, 11));
            borderCorals.push_back(Coral((rSide - 0.90f) * cosf(radA), 0.08f, (rSide - 0.90f) * sinf(radA), 0.72f, CORAL_FAN, 0.95f, 0.25f, 0.32f, 12));
        }
    }
}

void CentralSquare::InitBubbles()
{
    bubbles.clear();
    const int count = 28;
    bubbles.reserve(count);

    for (int i = 0; i < count; i++) {
        FountainBubble b;
        float fi = (float)i;
        float a = fi * 2.39996f;
        float dist = (i % 4 == 0) ? (0.18f + 0.18f * (i % 3)) : (0.55f + 0.42f * sinf(fi * 1.7f));
        if (dist < 0.0f) dist = -dist;
        if (dist > 2.3f) dist = 2.3f;

        b.xOffset = dist * cosf(a);
        b.zOffset = dist * sinf(a);
        b.height = 0.65f + (6.6f * ((float)i / count));
        b.radius = 0.09f + 0.08f * (0.5f + 0.5f * sinf(fi * 3.1f));
        b.speed = 0.85f + 0.55f * (0.5f + 0.5f * cosf(fi * 2.3f));
        b.swayAmp = 0.08f + 0.12f * (0.5f + 0.5f * sinf(fi * 1.9f));
        b.swayPhase = fi * 0.95f;
        bubbles.push_back(b);
    }
}

void CentralSquare::LoadTextures(const char* tileFile, const char* pathFile)
{
    FILE* f1 = (tileFile != NULL) ? fopen(tileFile, "rb") : NULL;
    if (f1 != NULL) { fclose(f1); tileTex.Load((char*)tileFile); }
    else { tileTex.BuildColorTexture(182, 194, 200); }

    FILE* f2 = (pathFile != NULL) ? fopen(pathFile, "rb") : NULL;
    if (f2 != NULL) { fclose(f2); pathTex.Load((char*)pathFile); }
    else { pathTex.BuildColorTexture(142, 155, 168); }

    FILE* f3 = fopen("textures/079.bmp", "rb");
    if (f3 != NULL) { fclose(f3); edgeTex.Load((char*)"textures/079.bmp"); }
    else { edgeTex.BuildColorTexture(82, 88, 96); }

    FILE* f4 = fopen("textures/058.bmp", "rb");
    if (f4 != NULL) { fclose(f4); fountainTex.Load((char*)"textures/058.bmp"); }
    else { fountainTex.BuildColorTexture(170, 175, 182); }

    FILE* f5 = fopen("textures/water_1000.bmp", "rb");
    if (f5 != NULL) { fclose(f5); waterTex.Load((char*)"textures/water_1000.bmp"); }
    else { waterTex.BuildColorTexture(52, 170, 205); }

    texturesLoaded = true;
}

void CentralSquare::Update(float dt)
{
    if (dt <= 0.0f) return;
    if (dt > 0.1f) dt = 0.1f;

    animTime += dt;
    for (size_t i = 0; i < bubbles.size(); i++) {
        bubbles[i].height += bubbles[i].speed * dt;
        if (bubbles[i].height > 7.4f) {
            bubbles[i].height = 0.65f;
        }
    }
}

void CentralSquare::DrawBox(float cx, float cy, float cz,
    float sx, float sy, float sz,
    float uScale, float vScale)
{
    float hx = sx * 0.5f, hy = sy * 0.5f, hz = sz * 0.5f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, 0.0f); glVertex3f(cx + hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy + hy, cz + hz);
    glTexCoord2f(0.0f, vScale); glVertex3f(cx - hx, cy + hy, cz + hz);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, 0.0f); glVertex3f(cx - hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx - hx, cy + hy, cz - hz);
    glTexCoord2f(0.0f, vScale); glVertex3f(cx + hx, cy + hy, cz - hz);

    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx + hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, 0.0f); glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy + hy, cz - hz);
    glTexCoord2f(0.0f, vScale); glVertex3f(cx + hx, cy + hy, cz + hz);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, 0.0f); glVertex3f(cx - hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx - hx, cy + hy, cz + hz);
    glTexCoord2f(0.0f, vScale); glVertex3f(cx - hx, cy + hy, cz - hz);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy + hy, cz + hz);
    glTexCoord2f(uScale, 0.0f); glVertex3f(cx + hx, cy + hy, cz + hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy + hy, cz - hz);
    glTexCoord2f(0.0f, vScale); glVertex3f(cx - hx, cy + hy, cz - hz);

    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, 0.0f); glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy - hy, cz + hz);
    glTexCoord2f(0.0f, vScale); glVertex3f(cx - hx, cy - hy, cz + hz);
    glEnd();
}

void CentralSquare::DrawRingWall(float innerR, float outerR, float yBottom, float yTop, int slices)
{
    float h = yTop - yBottom;
    glPushMatrix();
    glTranslatef(0.0f, yBottom, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluCylinder(quadric, outerR, outerR, h, slices, 1);

    gluQuadricOrientation(quadric, GLU_INSIDE);
    gluCylinder(quadric, innerR, innerR, h, slices, 1);

    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    glTranslatef(0.0f, 0.0f, h);
    gluDisk(quadric, innerR, outerR, slices, 1);

    glPopMatrix();
}

void CentralSquare::DrawPlazaFloor()
{
    const int slices = 36;
    GLfloat amb[] = { 0.35f, 0.38f, 0.42f, 1.0f };
    GLfloat diff[] = { 0.78f, 0.84f, 0.88f, 1.0f };
    GLfloat spec[] = { 0.15f, 0.16f, 0.18f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 12);

    tileTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(0.78f, 0.84f, 0.88f);

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(0.0f, 0.08f, 0.0f);
    for (int i = slices; i >= 0; i--) {
        float a = (2.0f * SQ_PI) * ((float)i / slices);
        float px = plazaRadius * cosf(a);
        float pz = plazaRadius * sinf(a);
        glTexCoord2f(px * 0.25f, pz * 0.25f);
        glVertex3f(px, 0.08f, pz);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);

    GLfloat rimAmb[] = { 0.28f, 0.30f, 0.34f, 1.0f };
    GLfloat rimDiff[] = { 0.56f, 0.60f, 0.65f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, rimAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, rimDiff);
    edgeTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);

    DrawRingWall(plazaRadius - 0.15f, plazaRadius + 0.55f, 0.0f, 0.16f, slices);
    glDisable(GL_TEXTURE_2D);
}

void CentralSquare::DrawEdgePillars()
{
    float anglesDeg[8] = { 22.0f, 68.0f, 112.0f, 158.0f, 202.0f, 248.0f, 292.0f, 338.0f };

    GLfloat postAmb[] = { 0.26f, 0.28f, 0.32f, 1.0f };
    GLfloat postDiff[] = { 0.58f, 0.62f, 0.68f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, postAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, postDiff);
    edgeTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);

    for (int i = 0; i < 8; i++) {
        float rad = anglesDeg[i] * SQ_PI / 180.0f;
        float px = (plazaRadius + 0.1f) * cosf(rad);
        float pz = (plazaRadius + 0.1f) * sinf(rad);
        DrawBox(px, 0.45f, pz, 0.65f, 0.90f, 0.65f);
        DrawBox(px, 0.96f, pz, 0.85f, 0.14f, 0.85f);
    }
    glDisable(GL_TEXTURE_2D);
}

void CentralSquare::DrawPathway(float startDist, float length, float width,
    float markerR, float markerG, float markerB)
{
    float endDist = startDist + length;
    float midZ = -(startDist + length * 0.5f);
    float halfW = width * 0.5f;

    GLfloat pAmb[] = { 0.30f, 0.33f, 0.38f, 1.0f };
    GLfloat pDiff[] = { 0.66f, 0.72f, 0.78f, 1.0f };
    GLfloat pSpec[] = { 0.08f, 0.08f, 0.10f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, pAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, pDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, pSpec);

    // خامة الطريق الأصلية تبقى موجودة؛ إزالة الرمل تتم من طبقة الأرضية وليس بحذف الخامة.
    pathTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);          glVertex3f(-halfW, 0.05f, -startDist);
    glTexCoord2f(2.0f, 0.0f);          glVertex3f(halfW, 0.05f, -startDist);
    glTexCoord2f(2.0f, length * 0.3f); glVertex3f(halfW, 0.05f, -endDist);
    glTexCoord2f(0.0f, length * 0.3f); glVertex3f(-halfW, 0.05f, -endDist);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    edgeTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);
    DrawBox(-halfW - 0.18f, 0.10f, midZ, 0.36f, 0.20f, length, 1.0f, length * 0.25f);
    DrawBox(halfW + 0.18f, 0.10f, midZ, 0.36f, 0.20f, length, 1.0f, length * 0.25f);
    glDisable(GL_TEXTURE_2D);

    GLfloat cAmb[] = { 0.25f, 0.27f, 0.30f, 1.0f };
    GLfloat cDiff[] = { 0.52f, 0.56f, 0.62f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, cAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, cDiff);
    glColor3f(0.52f, 0.56f, 0.62f);

    GLfloat sDiff[] = { 0.85f, 0.88f, 0.90f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, sDiff);
    glColor3f(0.85f, 0.88f, 0.90f);
    for (float d = startDist + 2.5f; d < endDist - 1.5f; d += 4.2f) {
        DrawBox(0.0f, 0.065f, -d, 1.1f, 0.03f, 1.6f);
    }

    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    for (int side = -1; side <= 1; side += 2) {
        float px = side * (halfW + 0.45f);
        float pz = -(startDist + 1.2f);

        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, cDiff);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
        edgeTex.Use();
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glColor3f(1.0f, 1.0f, 1.0f);
        DrawBox(px, 0.90f, pz, 0.45f, 1.80f, 0.45f);
        glDisable(GL_TEXTURE_2D);

        GLfloat emit[] = { markerR * 0.55f, markerG * 0.55f, markerB * 0.55f, 1.0f };
        GLfloat mDiff[] = { markerR, markerG, markerB, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mDiff);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
        glColor3f(markerR, markerG, markerB);

        glPushMatrix();
        glTranslatef(px, 2.02f, pz);
        gluQuadricOrientation(quadric, GLU_OUTSIDE);
        gluSphere(quadric, 0.28, 12, 10);
        glPopMatrix();

        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    }
}

void CentralSquare::DrawAllPathways()
{
    float start = plazaRadius - 0.35f;

    glPushMatrix();
    DrawPathway(start, pathLength, pathWidth, 1.00f, 0.72f, 0.16f); // -Z: HouseDistrict
    glPopMatrix();

    glPushMatrix();
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    DrawPathway(start, pathLength, pathWidth, 0.95f, 0.28f, 0.24f); // +X: Restaurant
    glPopMatrix();

    glPushMatrix();
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    DrawPathway(start, pathLength, pathWidth, 0.88f, 0.34f, 0.88f); // -X: JellyfishPark
    glPopMatrix();

    glPushMatrix();
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    DrawPathway(start, pathLength, pathWidth, 0.20f, 0.78f, 0.98f); // +Z: SeaPort / RocketPlatform
    glPopMatrix();
}

void CentralSquare::DrawFountainOpaque()
{
    const int slices = 28;
    GLfloat stAmb[] = { 0.30f, 0.34f, 0.38f, 1.0f };
    GLfloat stDiff[] = { 0.68f, 0.74f, 0.78f, 1.0f };
    GLfloat stSpec[] = { 0.25f, 0.28f, 0.30f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, stAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, stDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, stSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 20);
    fountainTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(0.68f, 0.74f, 0.78f);

    DrawRingWall(2.95f, 3.45f, 0.08f, 0.78f, slices);

    glDisable(GL_TEXTURE_2D);
    GLfloat poolAmb[] = { 0.35f, 0.38f, 0.42f, 1.0f };
    GLfloat poolDiff[] = { 0.78f, 0.84f, 0.88f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, poolAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, poolDiff);
    tileTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(0.0f, 0.14f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluDisk(quadric, 0.0f, 3.05f, slices, 1);
    glPopMatrix();

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, stAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, stDiff);
    fountainTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(0.68f, 0.74f, 0.78f);

    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.75f, 0.42f, 1.75f, 18, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.65f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.42f, 1.38f, 0.35f, 22, 1);
    glPopMatrix();
    DrawRingWall(1.18f, 1.38f, 1.98f, 2.20f, 22);

    glPushMatrix();
    glTranslatef(0.0f, 2.00f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.34f, 0.18f, 0.65f, 16, 1);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
    GLfloat pearlEmit[] = { 0.25f, 0.65f, 0.75f, 1.0f };
    GLfloat pearlDiff[] = { 0.65f, 0.95f, 1.00f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, pearlDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, pearlEmit);
    glColor3f(0.65f, 0.95f, 1.00f);

    glPushMatrix();
    glTranslatef(0.0f, 2.85f + 0.10f * sinf(animTime * 2.0f), 0.0f);
    gluSphere(quadric, 0.34, 16, 12);
    glPopMatrix();

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
}

void CentralSquare::DrawTexturedWaterDisk(float y, float radius, int slices)
{
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(0.0f, y, 0.0f);

    for (int i = 0; i <= slices; i++) {
        float a = (2.0f * SQ_PI) * ((float)i / slices);
        float x = radius * cosf(a);
        float z = radius * sinf(a);
        glTexCoord2f(0.5f + 0.5f * cosf(a), 0.5f + 0.5f * sinf(a));
        glVertex3f(x, y, z);
    }
    glEnd();
}

void CentralSquare::DrawFountainTransparent()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat waterAmb[] = { 0.35f, 0.58f, 0.65f, 0.82f };
    GLfloat waterDiff[] = { 0.72f, 0.92f, 0.98f, 0.82f };
    GLfloat waterSpec[] = { 0.85f, 0.95f, 1.00f, 0.75f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, waterAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, waterDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, waterSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 80);
    waterTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor4f(0.92f, 0.98f, 1.00f, 0.82f);

    DrawTexturedWaterDisk(0.62f, 2.98f, 48);
    DrawTexturedWaterDisk(2.10f, 1.20f, 36);

    glDisable(GL_TEXTURE_2D);
    GLfloat sprayDiff[] = { 0.65f, 0.95f, 1.00f, 0.22f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, sprayDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, sprayDiff);
    glColor4f(0.65f, 0.95f, 1.00f, 0.22f);

    glPushMatrix();
    glTranslatef(0.0f, 2.65f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.14f, 0.65f, 1.45f, 16, 1);
    glPopMatrix();

    GLfloat bubDiff[] = { 0.75f, 0.96f, 1.00f, 0.46f };
    GLfloat bubEmit[] = { 0.18f, 0.36f, 0.42f, 0.45f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, bubDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, bubDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, bubEmit);
    glColor4f(0.75f, 0.96f, 1.00f, 0.46f);

    for (size_t i = 0; i < bubbles.size(); i++) {
        const FountainBubble& b = bubbles[i];
        float swayX = b.swayAmp * sinf(animTime * 2.2f + b.swayPhase);
        float swayZ = b.swayAmp * cosf(animTime * 1.8f + b.swayPhase);

        glPushMatrix();
        glTranslatef(b.xOffset + swayX, b.height, b.zOffset + swayZ);
        gluSphere(quadric, b.radius, 10, 8);
        glPopMatrix();
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void CentralSquare::Draw()
{
    if (!visible) return;
    if (!texturesLoaded) LoadTextures("textures/092.bmp", "textures/088.bmp");
    EnsureQuadric();
    if (quadric == nullptr) return;

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    DrawPlazaFloor();
    DrawEdgePillars();
    DrawAllPathways();
    DrawFountainOpaque();

    for (size_t i = 0; i < borderRocks.size(); i++) {
        borderRocks[i].Draw();
    }
    for (size_t i = 0; i < borderCorals.size(); i++) {
        borderCorals[i].Draw();
    }

    DrawFountainTransparent();

    glPopMatrix();
    glPopAttrib();
}
