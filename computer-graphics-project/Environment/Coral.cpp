#include "Coral.h"
#include <cmath>

static const float CORAL_PI = 3.14159265f;

Coral::Coral()
    : coralType(CORAL_BRANCH), size(1.0f),
    colorR(1.0f), colorG(0.35f), colorB(0.55f),
    seed(1), quadric(nullptr)
{
}

Coral::Coral(float px, float py, float pz, float s, int type,
    float r, float g, float b, int sd)
    : coralType(type), size(s),
    colorR(r), colorG(g), colorB(b),
    seed(sd), quadric(nullptr)
{
    SetPosition(px, py, pz);
}

Coral::Coral(const Coral& other)
    : Object3D(other),
    coralType(other.coralType), size(other.size),
    colorR(other.colorR), colorG(other.colorG), colorB(other.colorB),
    seed(other.seed), quadric(nullptr)
{
}

Coral& Coral::operator=(const Coral& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        coralType = other.coralType;
        size = other.size;
        colorR = other.colorR;
        colorG = other.colorG;
        colorB = other.colorB;
        seed = other.seed;
    }
    return *this;
}

Coral::~Coral()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Coral::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Coral::Init()
{
    EnsureQuadric();
}

void Coral::Update(float)
{
}

void Coral::DrawBranchRecursive(float length, float radius, int depth, float angleSeed)
{
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, radius, radius * 0.72f, length, 8, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, length, 0.0f);
    gluSphere(quadric, radius * 0.80f, 8, 6);

    if (depth > 0) {
        int branches = (depth == 2) ? 3 : 2;
        for (int i = 0; i < branches; i++) {
            float yaw = (360.0f / branches) * i + angleSeed * 37.0f;
            float tilt = 28.0f + 12.0f * sinf(angleSeed + i * 2.1f);
            glPushMatrix();
            glRotatef(yaw, 0.0f, 1.0f, 0.0f);
            glRotatef(tilt, 0.0f, 0.0f, 1.0f);
            DrawBranchRecursive(length * 0.72f, radius * 0.68f, depth - 1, angleSeed + i + 1.3f);
            glPopMatrix();
        }
    }
    glPopMatrix();
}

void Coral::DrawTubeCluster()
{
    const int count = 6;
    float s = (float)seed;

    for (int i = 0; i < count; i++) {
        float a = (2.0f * CORAL_PI) * ((float)i / count) + s * 0.4f;
        float dist = (i == 0) ? 0.0f : (0.34f * size);
        float h = size * (0.95f + 0.55f * (0.5f + 0.5f * sinf(s * 2.1f + i * 1.9f)));
        float baseR = size * (0.14f + 0.05f * cosf(i * 2.3f + s));
        float topR = baseR * 1.18f;
        float tilt = (i == 0) ? 0.0f : (10.0f + 7.0f * sinf(i + s));

        glPushMatrix();
        glTranslatef(dist * cosf(a), -0.02f, dist * sinf(a));
        glRotatef(a * 180.0f / CORAL_PI, 0.0f, 1.0f, 0.0f);
        glRotatef(tilt, 0.0f, 0.0f, 1.0f);

        GLfloat diff[] = { colorR, colorG, colorB, 1.0f };
        GLfloat amb[] = { colorR * 0.4f, colorG * 0.4f, colorB * 0.4f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
        glColor3f(colorR, colorG, colorB);

        glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, baseR, topR, h, 10, 1);

        glTranslatef(0.0f, 0.0f, h);
        gluDisk(quadric, topR * 0.62f, topR, 10, 1);

        GLfloat holeDiff[] = { colorR * 0.25f, colorG * 0.25f, colorB * 0.25f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, holeDiff);
        glColor3f(colorR * 0.25f, colorG * 0.25f, colorB * 0.25f);
        glTranslatef(0.0f, 0.0f, -0.04f);
        gluDisk(quadric, 0.0f, topR * 0.65f, 10, 1);
        glPopMatrix();

        glPopMatrix();
    }
}

void Coral::DrawBrainCoral()
{
    const int stacks = 7;
    const int slices = 14;
    float s = (float)seed;

    glBegin(GL_QUADS);
    for (int i = 0; i < stacks; i++) {
        float phi0 = (CORAL_PI * 0.5f) * ((float)i / stacks);
        float phi1 = (CORAL_PI * 0.5f) * ((float)(i + 1) / stacks);

        for (int j = 0; j < slices; j++) {
            float th0 = (2.0f * CORAL_PI) * ((float)j / slices);
            float th1 = (2.0f * CORAL_PI) * ((float)(j + 1) / slices);

            float phis[4] = { phi0, phi1, phi1, phi0 };
            float ths[4] = { th0, th0, th1, th1 };

            for (int k = 0; k < 4; k++) {
                float p = phis[k];
                float t = ths[k];
                float groove = 1.0f + 0.09f * sinf(t * 7.0f + s) * cosf(p * 5.0f + s);
                float rx = size * 0.85f * groove;
                float ry = size * 0.62f * groove;

                float nx = cosf(p) * cosf(t);
                float ny = sinf(p);
                float nz = cosf(p) * sinf(t);
                glNormal3f(nx, ny, nz);
                glVertex3f(rx * nx, ry * ny, rx * nz);
            }
        }
    }
    glEnd();
}

void Coral::DrawFanCoral()
{
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, size * 0.10f, size * 0.07f, size * 0.45f, 8, 1);
    glPopMatrix();

    const int blades = 3;
    const int segs = 12;
    for (int b = 0; b < blades; b++) {
        glPushMatrix();
        glTranslatef(0.0f, size * 0.35f, 0.0f);
        glRotatef(b * 60.0f + (float)seed * 19.0f, 0.0f, 1.0f, 0.0f);

        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        for (int i = 0; i <= segs; i++) {
            float a = -CORAL_PI * 0.42f + (CORAL_PI * 0.84f) * ((float)i / segs);
            float wave = 1.0f + 0.16f * sinf(i * 2.2f + (float)seed + b);
            float r = size * 1.15f * wave;
            float zOffset = 0.08f * size * sinf(a * 4.0f + b);
            glVertex3f(r * sinf(a), r * cosf(a), zOffset);
        }
        glEnd();

        glPopMatrix();
    }
}

void Coral::Draw()
{
    if (!visible) return;
    EnsureQuadric();
    if (quadric == nullptr) return;

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    glDisable(GL_TEXTURE_2D);

    GLfloat amb[] = { colorR * 0.42f, colorG * 0.42f, colorB * 0.42f, 1.0f };
    GLfloat diff[] = { colorR, colorG, colorB, 1.0f };
    GLfloat spec[] = { 0.18f, 0.18f, 0.18f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 16);
    glColor3f(colorR, colorG, colorB);

    if (coralType == CORAL_TUBE)       DrawTubeCluster();
    else if (coralType == CORAL_BRAIN) DrawBrainCoral();
    else if (coralType == CORAL_FAN)   DrawFanCoral();
    else                               DrawBranchRecursive(size * 0.85f, size * 0.12f, 2, (float)seed);

    glPopMatrix();
    glPopAttrib();
}