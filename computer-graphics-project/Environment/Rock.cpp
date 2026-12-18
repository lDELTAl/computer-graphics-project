#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "Rock.h"
#include <cmath>
#include <cstdio>

static const float ROCK_PI = 3.14159265f;

static void CalcOutwardNormal(const float p0[3], const float p1[3], const float p2[3],
    float refX, float refY, float refZ,
    float& nx, float& ny, float& nz)
{
    float ux = p1[0] - p0[0], uy = p1[1] - p0[1], uz = p1[2] - p0[2];
    float vx = p2[0] - p0[0], vy = p2[1] - p0[1], vz = p2[2] - p0[2];

    nx = uy * vz - uz * vy;
    ny = uz * vx - ux * vz;
    nz = ux * vy - uy * vx;

    float len = sqrtf(nx * nx + ny * ny + nz * nz);
    if (len > 0.0001f) {
        nx /= len; ny /= len; nz /= len;
    }
    if (nx * refX + ny * refY + nz * refZ < 0.0f) {
        nx = -nx; ny = -ny; nz = -nz;
    }
}

Rock::Rock()
    : shapeType(ROCK_BOULDER), baseRadius(1.4f), height(1.4f),
    colorR(0.48f), colorG(0.50f), colorB(0.54f), seed(1), textureLoaded(false)
{
}

Rock::Rock(float px, float py, float pz, float radius, float h,
    int type, float r, float g, float b, int s)
    : shapeType(type), baseRadius(radius), height(h),
    colorR(r), colorG(g), colorB(b), seed(s), textureLoaded(false)
{
    SetPosition(px, py, pz);
}

void Rock::Init()
{
    LoadTexture("textures/rock.bmp");
}

void Rock::Update(float)
{
}

float Rock::GetCollisionRadius() const
{
    float maxXZ = (scale[0] > scale[2]) ? scale[0] : scale[2];
    return baseRadius * maxXZ;
}

void Rock::LoadTexture(const char* filename)
{
    FILE* f = (filename != NULL) ? fopen(filename, "rb") : NULL;
    if (f != NULL) {
        fclose(f);
        rockTex.Load((char*)filename);
    }
    else {
        rockTex.BuildColorTexture(220, 220, 220);
    }
    textureLoaded = true;
}

void Rock::DrawBoulder()
{
    const int stacks = 7;
    const int slices = 10;
    float s = (float)seed;

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < stacks; i++) {
        float phi0 = -ROCK_PI * 0.35f + (ROCK_PI * 0.85f) * ((float)i / stacks);
        float phi1 = -ROCK_PI * 0.35f + (ROCK_PI * 0.85f) * ((float)(i + 1) / stacks);

        for (int j = 0; j < slices; j++) {
            float th0 = (2.0f * ROCK_PI) * ((float)j / slices);
            float th1 = (2.0f * ROCK_PI) * ((float)(j + 1) / slices);

            float pts[4][3];
            float uvs[4][2] = {
                { (float)j / slices, (float)i / stacks },
                { (float)(j + 1) / slices, (float)i / stacks },
                { (float)(j + 1) / slices, (float)(i + 1) / stacks },
                { (float)j / slices, (float)(i + 1) / stacks }
            };
            float phis[4] = { phi0, phi0, phi1, phi1 };
            float ths[4] = { th0, th1, th1, th0 };

            for (int k = 0; k < 4; k++) {
                float p = phis[k];
                float t = ths[k];
                float bump = 1.0f
                    + 0.18f * sinf(p * 3.0f + s * 1.3f) * cosf(t * 2.0f + s)
                    + 0.10f * sinf(t * 4.0f - p * 2.0f + s * 0.7f);
                float rx = baseRadius * bump;
                float ry = height * 0.60f * bump;
                float pyVal = (sinf(p) + 0.55f) * ry;
                if (pyVal < -0.08f) pyVal = -0.08f;

                pts[k][0] = rx * cosf(p) * cosf(t);
                pts[k][1] = pyVal;
                pts[k][2] = rx * cosf(p) * sinf(t);
            }

            float nx, ny, nz;
            float cx = (pts[0][0] + pts[1][0] + pts[2][0]) / 3.0f;
            float cy = (pts[0][1] + pts[1][1] + pts[2][1]) / 3.0f - height * 0.35f;
            float cz = (pts[0][2] + pts[1][2] + pts[2][2]) / 3.0f;

            CalcOutwardNormal(pts[0], pts[2], pts[1], cx, cy, cz, nx, ny, nz);
            glNormal3f(nx, ny, nz);
            glTexCoord2f(uvs[0][0], uvs[0][1]); glVertex3fv(pts[0]);
            glTexCoord2f(uvs[2][0], uvs[2][1]); glVertex3fv(pts[2]);
            glTexCoord2f(uvs[1][0], uvs[1][1]); glVertex3fv(pts[1]);

            CalcOutwardNormal(pts[0], pts[3], pts[2], cx, cy, cz, nx, ny, nz);
            glNormal3f(nx, ny, nz);
            glTexCoord2f(uvs[0][0], uvs[0][1]); glVertex3fv(pts[0]);
            glTexCoord2f(uvs[3][0], uvs[3][1]); glVertex3fv(pts[3]);
            glTexCoord2f(uvs[2][0], uvs[2][1]); glVertex3fv(pts[2]);
        }
    }
    glEnd();
}

void Rock::DrawFlatSlab()
{
    const int sides = 9;
    float s = (float)seed;
    float ringY[3] = { -0.05f, height * 0.55f, height };
    float ringR[3] = { baseRadius * 1.05f, baseRadius * 0.96f, baseRadius * 0.78f };

    float ring[3][9][3];
    for (int t = 0; t < 3; t++) {
        for (int i = 0; i < sides; i++) {
            float a = (2.0f * ROCK_PI) * ((float)i / sides);
            float jag = 1.0f + 0.16f * sinf(a * 3.0f + s + t * 0.9f);
            ring[t][i][0] = ringR[t] * jag * cosf(a);
            ring[t][i][1] = ringY[t];
            ring[t][i][2] = ringR[t] * jag * sinf(a);
        }
    }

    glBegin(GL_QUADS);
    for (int t = 0; t < 2; t++) {
        for (int i = 0; i < sides; i++) {
            int next = (i + 1) % sides;
            float nx, ny, nz;
            float refX = (ring[t][i][0] + ring[t][next][0]) * 0.5f;
            float refZ = (ring[t][i][2] + ring[t][next][2]) * 0.5f;
            CalcOutwardNormal(ring[t][i], ring[t + 1][i], ring[t + 1][next],
                refX, 0.2f, refZ, nx, ny, nz);

            glNormal3f(nx, ny, nz);
            glTexCoord2f((float)i / sides, (float)t * 0.5f); glVertex3fv(ring[t][i]);
            glTexCoord2f((float)i / sides, (float)(t + 1) * 0.5f); glVertex3fv(ring[t + 1][i]);
            glTexCoord2f((float)(i + 1) / sides, (float)(t + 1) * 0.5f); glVertex3fv(ring[t + 1][next]);
            glTexCoord2f((float)(i + 1) / sides, (float)t * 0.5f); glVertex3fv(ring[t][next]);
        }
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(0.0f, height + 0.04f, 0.0f);
    for (int i = sides; i >= 0; i--) {
        int idx = i % sides;
        float a = (2.0f * ROCK_PI) * ((float)idx / sides);
        glTexCoord2f(0.5f + 0.45f * cosf(a), 0.5f + 0.45f * sinf(a));
        glVertex3fv(ring[2][idx]);
    }
    glEnd();
}

void Rock::DrawPillar()
{
    const int sides = 8;
    const int tiers = 4;
    float s = (float)seed;
    float scalePerTier[4] = { 1.05f, 0.85f, 0.60f, 0.26f };
    float driftX[4] = { 0.0f, 0.12f * sinf(s), -0.10f * cosf(s), 0.08f * sinf(s * 1.5f) };
    float driftZ[4] = { 0.0f, 0.10f * cosf(s),  0.08f * sinf(s), -0.06f * cosf(s * 1.3f) };

    float ring[4][8][3];
    for (int t = 0; t < tiers; t++) {
        float py = (t == 0) ? -0.08f : (height * ((float)t / (tiers - 1)));
        for (int i = 0; i < sides; i++) {
            float a = (2.0f * ROCK_PI) * ((float)i / sides);
            float jag = 1.0f + 0.20f * sinf(a * 3.0f + s * 1.7f + t * 1.1f);
            float r = baseRadius * scalePerTier[t] * jag;
            ring[t][i][0] = driftX[t] * baseRadius + r * cosf(a);
            ring[t][i][1] = py;
            ring[t][i][2] = driftZ[t] * baseRadius + r * sinf(a);
        }
    }

    glBegin(GL_QUADS);
    for (int t = 0; t < tiers - 1; t++) {
        for (int i = 0; i < sides; i++) {
            int next = (i + 1) % sides;
            float nx, ny, nz;
            float refX = (ring[t][i][0] + ring[t][next][0]) * 0.5f - driftX[t] * baseRadius;
            float refZ = (ring[t][i][2] + ring[t][next][2]) * 0.5f - driftZ[t] * baseRadius;
            CalcOutwardNormal(ring[t][i], ring[t + 1][i], ring[t + 1][next],
                refX, 0.15f, refZ, nx, ny, nz);

            glNormal3f(nx, ny, nz);
            glTexCoord2f((float)i / sides, (float)t * 0.6f); glVertex3fv(ring[t][i]);
            glTexCoord2f((float)i / sides, (float)(t + 1) * 0.6f); glVertex3fv(ring[t + 1][i]);
            glTexCoord2f((float)(i + 1) / sides, (float)(t + 1) * 0.6f); glVertex3fv(ring[t + 1][next]);
            glTexCoord2f((float)(i + 1) / sides, (float)t * 0.6f); glVertex3fv(ring[t][next]);
        }
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(driftX[tiers - 1] * baseRadius, height + 0.18f, driftZ[tiers - 1] * baseRadius);
    for (int i = sides; i >= 0; i--) {
        int idx = i % sides;
        glTexCoord2f((float)idx / sides, 1.0f);
        glVertex3fv(ring[tiers - 1][idx]);
    }
    glEnd();
}

void Rock::DrawArch()
{
    const int segs = 10;
    const int sides = 6;
    float s = (float)seed;
    float archR = baseRadius;
    float archH = height;

    float pts[11][6][3];
    float centers[11][3];

    for (int i = 0; i <= segs; i++) {
        float a = ROCK_PI * ((float)i / segs);
        float cx = -archR * cosf(a);
        float cy = archH * sinf(a) - 0.08f;
        float cz = 0.0f;

        centers[i][0] = cx; centers[i][1] = cy; centers[i][2] = cz;

        float radX = -archH * cosf(a);
        float radY = archR * sinf(a);
        float rLen = sqrtf(radX * radX + radY * radY);
        if (rLen > 0.0001f) { radX /= rLen; radY /= rLen; }

        float taper = 1.0f - 0.25f * sinf(a);
        for (int j = 0; j < sides; j++) {
            float b = (2.0f * ROCK_PI) * ((float)j / sides);
            float tubeR = archR * 0.26f * taper * (1.0f + 0.14f * sinf(b * 3.0f + a * 2.0f + s));
            pts[i][j][0] = cx + tubeR * cosf(b) * radX;
            pts[i][j][1] = cy + tubeR * cosf(b) * radY;
            pts[i][j][2] = cz + tubeR * sinf(b);
        }
    }

    glBegin(GL_QUADS);
    for (int i = 0; i < segs; i++) {
        float cx = (centers[i][0] + centers[i + 1][0]) * 0.5f;
        float cy = (centers[i][1] + centers[i + 1][1]) * 0.5f;
        float cz = (centers[i][2] + centers[i + 1][2]) * 0.5f;

        for (int j = 0; j < sides; j++) {
            int next = (j + 1) % sides;
            float midX = (pts[i][j][0] + pts[i + 1][next][0]) * 0.5f - cx;
            float midY = (pts[i][j][1] + pts[i + 1][next][1]) * 0.5f - cy;
            float midZ = (pts[i][j][2] + pts[i + 1][next][2]) * 0.5f - cz;

            float nx, ny, nz;
            CalcOutwardNormal(pts[i][j], pts[i][next], pts[i + 1][next],
                midX, midY, midZ, nx, ny, nz);

            glNormal3f(nx, ny, nz);
            glTexCoord2f((float)j / sides, (float)i / segs * 2.0f); glVertex3fv(pts[i][j]);
            glTexCoord2f((float)(j + 1) / sides, (float)i / segs * 2.0f); glVertex3fv(pts[i][next]);
            glTexCoord2f((float)(j + 1) / sides, (float)(i + 1) / segs * 2.0f); glVertex3fv(pts[i + 1][next]);
            glTexCoord2f((float)j / sides, (float)(i + 1) / segs * 2.0f); glVertex3fv(pts[i + 1][j]);
        }
    }
    glEnd();
}

void Rock::Draw()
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

    GLfloat amb[] = { colorR * 0.45f, colorG * 0.45f, colorB * 0.45f, 1.0f };
    GLfloat diff[] = { colorR, colorG, colorB, 1.0f };
    GLfloat spec[] = { 0.06f, 0.06f, 0.06f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 8);

    rockTex.Use();
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(colorR, colorG, colorB);

    if (shapeType == ROCK_FLAT)        DrawFlatSlab();
    else if (shapeType == ROCK_ARCH)   DrawArch();
    else if (shapeType == ROCK_PILLAR) DrawPillar();
    else                               DrawBoulder();

    glPopMatrix();
    glPopAttrib();
}