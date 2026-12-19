#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "SeaFloor.h"
#include <cmath>
#include <cstdio>

static float SFMax(float a, float b) { return (a > b) ? a : b; }
static float SFMin(float a, float b) { return (a < b) ? a : b; }

SeaFloor::SeaFloor()
    : width(240.0f), depth(240.0f), tileStep(8.0f),
    texRepeatPerTile(1.0f), textureLoaded(false)
{
}

void SeaFloor::Init()
{
    LoadTexture("textures/sand_source.bmp");
}

void SeaFloor::Update(float)
{
}

void SeaFloor::LoadTexture(const char* filename)
{
    FILE* f = (filename != NULL) ? fopen(filename, "rb") : NULL;
    if (f != NULL) {
        fclose(f);
        sandTex.Load((char*)filename);
    }
    else {
        // لون رملي احتياطي بحال عدم وجود textures/sand.bmp
        sandTex.BuildColorTexture(216, 194, 138);
    }
    textureLoaded = true;
}

float SeaFloor::GetHeight(float px, float pz)
{
    float dist = sqrtf(px * px + pz * pz);

    float flatSquare = dist - 13.0f;
    float flatPathNS = SFMax(fabsf(px) - 4.5f, fabsf(pz) - 52.0f);
    float flatPathEW = SFMax(fabsf(pz) - 4.5f, fabsf(px) - 52.0f);
    float d = SFMin(flatSquare, SFMin(flatPathNS, flatPathEW));

    float blend = d / 6.0f;
    if (blend < 0.0f) blend = 0.0f;
    if (blend > 1.0f) blend = 1.0f;
    blend = blend * blend * (3.0f - 2.0f * blend);

    float dunes = 0.55f * sinf(px * 0.10f) * cosf(pz * 0.09f)
        + 0.30f * sinf((px + pz) * 0.06f);

    float rim = 0.0f;
    if (dist > 52.0f) {
        float r = (dist - 52.0f) / 28.0f;
        if (r > 1.2f) r = 1.2f;
        rim = 6.5f * r * r;
    }

    return blend * dunes + rim;
}

void SeaFloor::ComputeNormal(float px, float pz, float& nx, float& ny, float& nz)
{
    const float eps = 0.5f;
    float hL = GetHeight(px - eps, pz);
    float hR = GetHeight(px + eps, pz);
    float hD = GetHeight(px, pz - eps);
    float hU = GetHeight(px, pz + eps);

    nx = hL - hR;
    ny = 2.0f * eps;
    nz = hD - hU;

    float len = sqrtf(nx * nx + ny * ny + nz * nz);
    if (len > 0.0001f) {
        nx /= len;
        ny /= len;
        nz /= len;
    }
    else {
        nx = 0.0f; ny = 1.0f; nz = 0.0f;
    }
}

void SeaFloor::Draw()
{
    if (!visible) return;
    if (!textureLoaded) Init();

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    GLfloat sandAmb[] = { 0.40f, 0.36f, 0.28f, 1.0f };
    GLfloat sandDiff[] = { 0.85f, 0.78f, 0.58f, 1.0f };
    GLfloat sandSpec[] = { 0.08f, 0.08f, 0.06f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, sandAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, sandDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, sandSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 5);

    sandTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(0.85f, 0.78f, 0.58f);

    float halfW = width * 0.5f;
    float halfD = depth * 0.5f;

    glBegin(GL_QUADS);
    for (float px = -halfW; px < halfW; px += tileStep) {
        for (float pz = -halfD; pz < halfD; pz += tileStep) {
            float x0 = px, x1 = px + tileStep;
            float z0 = pz, z1 = pz + tileStep;

            float y00 = GetHeight(x0, z0);
            float y01 = GetHeight(x0, z1);
            float y11 = GetHeight(x1, z1);
            float y10 = GetHeight(x1, z0);

            float nx, ny, nz;

            ComputeNormal(x0, z0, nx, ny, nz);
            glNormal3f(nx, ny, nz);
            glTexCoord2f(0.0f, 0.0f);
            glVertex3f(x0, y00, z0);

            ComputeNormal(x0, z1, nx, ny, nz);
            glNormal3f(nx, ny, nz);
            glTexCoord2f(0.0f, texRepeatPerTile);
            glVertex3f(x0, y01, z1);

            ComputeNormal(x1, z1, nx, ny, nz);
            glNormal3f(nx, ny, nz);
            glTexCoord2f(texRepeatPerTile, texRepeatPerTile);
            glVertex3f(x1, y11, z1);

            ComputeNormal(x1, z0, nx, ny, nz);
            glNormal3f(nx, ny, nz);
            glTexCoord2f(texRepeatPerTile, 0.0f);
            glVertex3f(x1, y10, z0);
        }
    }
    glEnd();

    glPopMatrix();
    glPopAttrib();
}
