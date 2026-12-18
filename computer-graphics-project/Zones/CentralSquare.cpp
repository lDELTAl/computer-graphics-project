#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "CentralSquare.h"
#include <cmath>
#include <cstdio>

static const float SQ_PI = 3.14159265f;

CentralSquare::CentralSquare()
    : plazaRadius(12.0f), pathLength(30.0f), pathWidth(6.4f),
    autoAnimate(true), texturesLoaded(false),
    animTime(0.0f), updatedExternally(false)
{
    InitDecorations();
    InitBubbles();
}

CentralSquare::CentralSquare(float pRadius, float pLen, float pWidth)
    : plazaRadius(pRadius), pathLength(pLen), pathWidth(pWidth),
    autoAnimate(true), texturesLoaded(false),
    animTime(0.0f), updatedExternally(false)
{
    InitDecorations();
    InitBubbles();
}

void CentralSquare::Init()
{
    LoadTextures("textures/square_tile.bmp", "textures/path.bmp");
    for (size_t i = 0; i < borderRocks.size(); i++) {
        borderRocks[i].Init();
    }
    for (size_t i = 0; i < borderCorals.size(); i++) {
        borderCorals[i].Init();
    }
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
    if (f1 != NULL) {
        fclose(f1);
        tileTex.Load((char*)tileFile);
    }
    else {
        tileTex.BuildColorTexture(182, 194, 200);
    }

    FILE* f2 = (pathFile != NULL) ? fopen(pathFile, "rb") : NULL;
    if (f2 != NULL) {
        fclose(f2);
        pathTex.Load((char*)pathFile);
    }
    else {
        pathTex.BuildColorTexture(142, 155, 168);
    }

    texturesLoaded = true;
}

void CentralSquare::SetAutoAnimate(bool enabled)
{
    autoAnimate = enabled;
}

void CentralSquare::Update(float dt)
{
    if (dt <= 0.0f) return;
    updatedExternally = true;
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
    float hx = sx * 0.5f;
    float hy = sy * 0.5f;
    float hz = sz * 0.5f;

    glBegin(GL_QUADS);
    // الأمام (+Z)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f);     glVertex3f(cx - hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, 0.0f);   glVertex3f(cx + hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy + hy, cz + hz);
    glTexCoord2f(0.0f, vScale);   glVertex3f(cx - hx, cy + hy, cz + hz);

    // الخلف (-Z)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f);     glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, 0.0f);   glVertex3f(cx - hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx - hx, cy + hy, cz - hz);
    glTexCoord2f(0.0f, vScale);   glVertex3f(cx + hx, cy + hy, cz - hz);

    // اليمين (+X)
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);     glVertex3f(cx + hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, 0.0f);   glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy + hy, cz - hz);
    glTexCoord2f(0.0f, vScale);   glVertex3f(cx + hx, cy + hy, cz + hz);

    // اليسار (-X)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);     glVertex3f(cx - hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, 0.0f);   glVertex3f(cx - hx, cy - hy, cz + hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx - hx, cy + hy, cz + hz);
    glTexCoord2f(0.0f, vScale);   glVertex3f(cx - hx, cy + hy, cz - hz);

    // الأعلى (+Y)
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);     glVertex3f(cx - hx, cy + hy, cz + hz);
    glTexCoord2f(uScale, 0.0f);   glVertex3f(cx + hx, cy + hy, cz + hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy + hy, cz - hz);
    glTexCoord2f(0.0f, vScale);   glVertex3f(cx - hx, cy + hy, cz - hz);

    // الأسفل (-Y)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);     glVertex3f(cx - hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, 0.0f);   glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(uScale, vScale); glVertex3f(cx + hx, cy - hy, cz + hz);
    glTexCoord2f(0.0f, vScale);   glVertex3f(cx - hx, cy - hy, cz + hz);
    glEnd();
}

void CentralSquare::DrawRingWall(GLUquadric* q, float innerR, float outerR,
    float yBottom, float yTop, int slices)
{
    float h = yTop - yBottom;

    glPushMatrix();
    glTranslatef(0.0f, yBottom, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

    gluQuadricOrientation(q, GLU_OUTSIDE);
    gluCylinder(q, outerR, outerR, h, slices, 1);

    gluQuadricOrientation(q, GLU_INSIDE);
    gluCylinder(q, innerR, innerR, h, slices, 1);

    gluQuadricOrientation(q, GLU_OUTSIDE);
    glTranslatef(0.0f, 0.0f, h);
    gluDisk(q, innerR, outerR, slices, 1);

    glPopMatrix();
}

void CentralSquare::DrawPlazaFloor(GLUquadric* q)
{
    const int slices = 36;

    GLfloat amb[] = { 0.35f, 0.38f, 0.42f, 1.0f };
    GLfloat diff[] = { 0.78f, 0.84f, 0.88f, 1.0f };
    GLfloat spec[] = { 0.15f, 0.16f, 0.18f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 12);

    tileTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);

    // لف عكس عقارب الساعة من الأعلى (+Y) حتى تتجه الوجوه لأعلى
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

    GLfloat mosaicAmb[] = { 0.12f, 0.32f, 0.38f, 1.0f };
    GLfloat mosaicDiff[] = { 0.25f, 0.65f, 0.72f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mosaicAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mosaicDiff);
    glColor3f(0.25f, 0.65f, 0.72f);

    glPushMatrix();
    glTranslatef(0.0f, 0.10f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(q, GLU_OUTSIDE);
    gluDisk(q, 4.4f, 5.4f, slices, 1);
    glPopMatrix();

    GLfloat rimAmb[] = { 0.28f, 0.30f, 0.34f, 1.0f };
    GLfloat rimDiff[] = { 0.56f, 0.60f, 0.65f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, rimAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, rimDiff);
    glColor3f(0.56f, 0.60f, 0.65f);

    DrawRingWall(q, plazaRadius - 0.15f, plazaRadius + 0.55f, 0.0f, 0.16f, slices);
}

void CentralSquare::DrawEdgePillars()
{
    float anglesDeg[8] = { 22.0f, 68.0f, 112.0f, 158.0f, 202.0f, 248.0f, 292.0f, 338.0f };

    GLfloat postAmb[] = { 0.26f, 0.28f, 0.32f, 1.0f };
    GLfloat postDiff[] = { 0.58f, 0.62f, 0.68f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, postAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, postDiff);
    glColor3f(0.58f, 0.62f, 0.68f);

    for (int i = 0; i < 8; i++) {
        float rad = anglesDeg[i] * SQ_PI / 180.0f;
        float px = (plazaRadius + 0.1f) * cosf(rad);
        float pz = (plazaRadius + 0.1f) * sinf(rad);

        DrawBox(px, 0.45f, pz, 0.65f, 0.90f, 0.65f);
        DrawBox(px, 0.96f, pz, 0.85f, 0.14f, 0.85f);
    }
}

void CentralSquare::DrawPathway(GLUquadric* q, float startDist, float length, float width,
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

    GLfloat cAmb[] = { 0.25f, 0.27f, 0.30f, 1.0f };
    GLfloat cDiff[] = { 0.52f, 0.56f, 0.62f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, cAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, cDiff);
    glColor3f(0.52f, 0.56f, 0.62f);

    DrawBox(-halfW - 0.18f, 0.10f, midZ, 0.36f, 0.20f, length);
    DrawBox(halfW + 0.18f, 0.10f, midZ, 0.36f, 0.20f, length);

    GLfloat sDiff[] = { 0.85f, 0.88f, 0.90f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, sDiff);
    glColor3f(0.85f, 0.88f, 0.90f);
    for (float d = startDist + 2.5f; d < endDist - 1.5f; d += 4.2f) {
        DrawBox(0.0f, 0.065f, -d, 1.1f, 0.03f, 1.6f);
    }

    for (int side = -1; side <= 1; side += 2) {
        float px = side * (halfW + 0.45f);
        float pz = -(startDist + 1.2f);

        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, cDiff);
        glColor3f(0.52f, 0.56f, 0.62f);
        DrawBox(px, 0.90f, pz, 0.45f, 1.80f, 0.45f);

        GLfloat emit[] = { markerR * 0.55f, markerG * 0.55f, markerB * 0.55f, 1.0f };
        GLfloat mDiff[] = { markerR, markerG, markerB, 1.0f };
        GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mDiff);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
        glColor3f(markerR, markerG, markerB);

        glPushMatrix();
        glTranslatef(px, 2.02f, pz);
        gluQuadricOrientation(q, GLU_OUTSIDE);
        gluSphere(q, 0.28, 12, 10);
        glPopMatrix();

        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    }
}

void CentralSquare::DrawAllPathways(GLUquadric* q)
{
    float start = plazaRadius - 0.35f;

    // 1. الممر الشمالي (-Z): حي المنازل (HouseDistrict) - برتقالي ذهبي
    glPushMatrix();
    glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
    DrawPathway(q, start, pathLength, pathWidth, 1.00f, 0.72f, 0.16f);
    glPopMatrix();

    // 2. الممر الشرقي (+X): المطعم البحري (Restaurant) - أحمر مرجاني
    glPushMatrix();
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    DrawPathway(q, start, pathLength, pathWidth, 0.95f, 0.28f, 0.24f);
    glPopMatrix();

    // 3. الممر الغربي (-X): حديقة قناديل البحر (JellyfishPark) - بنفسجي وردي
    glPushMatrix();
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    DrawPathway(q, start, pathLength, pathWidth, 0.88f, 0.34f, 0.88f);
    glPopMatrix();

    // 4. الممر الجنوبي (+Z): الميناء البحري ومنصة الصاروخ (SeaPort / RocketPlatform) - أزرق سماوي
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    DrawPathway(q, start, pathLength, pathWidth, 0.20f, 0.78f, 0.98f);
    glPopMatrix();
}

void CentralSquare::DrawFountainOpaque(GLUquadric* q)
{
    const int slices = 28;

    GLfloat stAmb[] = { 0.30f, 0.34f, 0.38f, 1.0f };
    GLfloat stDiff[] = { 0.68f, 0.74f, 0.78f, 1.0f };
    GLfloat stSpec[] = { 0.25f, 0.28f, 0.30f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, stAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, stDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, stSpec);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 20);
    glColor3f(0.68f, 0.74f, 0.78f);

    DrawRingWall(q, 2.95f, 3.45f, 0.08f, 0.78f, slices);

    GLfloat poolAmb[] = { 0.05f, 0.20f, 0.28f, 1.0f };
    GLfloat poolDiff[] = { 0.10f, 0.42f, 0.56f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, poolAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, poolDiff);
    glColor3f(0.10f, 0.42f, 0.56f);

    glPushMatrix();
    glTranslatef(0.0f, 0.14f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(q, GLU_OUTSIDE);
    gluDisk(q, 0.0f, 3.05f, slices, 1);
    glPopMatrix();

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, stAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, stDiff);
    glColor3f(0.68f, 0.74f, 0.78f);

    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(q, 0.75f, 0.42f, 1.75f, 18, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.65f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(q, 0.42f, 1.38f, 0.35f, 22, 1);
    glPopMatrix();
    DrawRingWall(q, 1.18f, 1.38f, 1.98f, 2.20f, 22);

    glPushMatrix();
    glTranslatef(0.0f, 2.00f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(q, 0.34f, 0.18f, 0.65f, 16, 1);
    glPopMatrix();

    GLfloat pearlEmit[] = { 0.25f, 0.65f, 0.75f, 1.0f };
    GLfloat pearlDiff[] = { 0.65f, 0.95f, 1.00f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, pearlDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, pearlEmit);
    glColor3f(0.65f, 0.95f, 1.00f);

    glPushMatrix();
    glTranslatef(0.0f, 2.85f + 0.10f * sinf(animTime * 2.0f), 0.0f);
    gluSphere(q, 0.34, 16, 12);
    glPopMatrix();

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
}

void CentralSquare::DrawFountainTransparent(GLUquadric* q)
{
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // 1. سطح الماء الشفاف داخل الحوض السفلي والطبق العلوي
    GLfloat waterAmb[] = { 0.12f, 0.45f, 0.58f, 0.52f };
    GLfloat waterDiff[] = { 0.22f, 0.78f, 0.95f, 0.52f };
    GLfloat waterSpec[] = { 0.85f, 0.95f, 1.00f, 0.75f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, waterAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, waterDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, waterSpec);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 80);
    glColor4f(0.22f, 0.78f, 0.95f, 0.52f);

    glPushMatrix();
    glTranslatef(0.0f, 0.62f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(q, GLU_OUTSIDE);
    gluDisk(q, 0.0f, 2.98f, 28, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 2.10f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(q, 0.0f, 1.20f, 22, 1);
    glPopMatrix();

    // 2. عمود رذاذ فقاعات خفيف فوق الفوهة
    GLfloat sprayDiff[] = { 0.65f, 0.95f, 1.00f, 0.22f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, sprayDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, sprayDiff);
    glColor4f(0.65f, 0.95f, 1.00f, 0.22f);

    glPushMatrix();
    glTranslatef(0.0f, 2.65f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(q, 0.14f, 0.65f, 1.45f, 16, 1);
    glPopMatrix();

    // 3. الفقاعات الصاعدة المتحركة
    GLfloat bubDiff[] = { 0.75f, 0.96f, 1.00f, 0.46f };
    GLfloat bubEmit[] = { 0.18f, 0.36f, 0.42f, 0.45f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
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
        gluSphere(q, b.radius, 10, 8);
        glPopMatrix();
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void CentralSquare::Draw()
{
    if (!visible) return;

    if (!texturesLoaded) {
        LoadTextures("textures/square_tile.bmp", "textures/path.bmp");
    }

    if (autoAnimate && !updatedExternally) {
        animTime += 0.025f;
        for (size_t i = 0; i < bubbles.size(); i++) {
            bubbles[i].height += bubbles[i].speed * 0.025f;
            if (bubbles[i].height > 7.4f) {
                bubbles[i].height = 0.65f;
            }
        }
    }

    glPushMatrix();
    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    GLUquadric* q = gluNewQuadric();
    if (q != NULL) {
        gluQuadricNormals(q, GLU_SMOOTH);

        // رسم جميع الأجزاء المعتمة أولاً
        DrawPlazaFloor(q);
        DrawEdgePillars();
        DrawAllPathways(q);
        DrawFountainOpaque(q);

        for (size_t i = 0; i < borderRocks.size(); i++) {
            borderRocks[i].Draw();
        }
        for (size_t i = 0; i < borderCorals.size(); i++) {
            borderCorals[i].Draw();
        }

        // رسم الماء والفقاعات الشفافة في النهاية
        DrawFountainTransparent(q);

        gluDeleteQuadric(q);
    }

    glPopMatrix();
}