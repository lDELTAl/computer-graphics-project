#include "SpongeBob.h"
#include <cmath>

static void SetSBMat(float r, float g, float b, float shininess = 16.0f)
{
    GLfloat amb[] = { r * 0.45f, g * 0.45f, b * 0.45f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.18f, 0.18f, 0.18f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

SpongeBob::SpongeBob()
    : quadric(nullptr), animTime(0.0f)
{
    // ﬁœ¯«„ »Ì  «·√‰«‰«” »«·‘„«· (-Z)
    SetPosition(12.0f, 0.0f, -34.0f);
    SetRotation(0.0f, 0.0f, 0.0f);
}

SpongeBob::SpongeBob(float px, float py, float pz)
    : quadric(nullptr), animTime(0.0f)
{
    SetPosition(px, py, pz);
}

SpongeBob::SpongeBob(const SpongeBob& other)
    : Object3D(other), quadric(nullptr), animTime(other.animTime)
{
}

SpongeBob& SpongeBob::operator=(const SpongeBob& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        animTime = other.animTime;
    }
    return *this;
}

SpongeBob::~SpongeBob()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void SpongeBob::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void SpongeBob::Init()
{
    EnsureQuadric();
}

void SpongeBob::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;
    animTime += deltaTime;
}

void SpongeBob::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
{
    float hx = sx * 0.5f, hy = sy * 0.5f, hz = sz * 0.5f;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(cx - hx, cy - hy, cz + hz); glVertex3f(cx + hx, cy - hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz + hz); glVertex3f(cx - hx, cy + hy, cz + hz);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(cx + hx, cy - hy, cz - hz); glVertex3f(cx - hx, cy - hy, cz - hz);
    glVertex3f(cx - hx, cy + hy, cz - hz); glVertex3f(cx + hx, cy + hy, cz - hz);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(cx + hx, cy - hy, cz + hz); glVertex3f(cx + hx, cy - hy, cz - hz);
    glVertex3f(cx + hx, cy + hy, cz - hz); glVertex3f(cx + hx, cy + hy, cz + hz);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(cx - hx, cy - hy, cz - hz); glVertex3f(cx - hx, cy - hy, cz + hz);
    glVertex3f(cx - hx, cy + hy, cz + hz); glVertex3f(cx - hx, cy + hy, cz - hz);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(cx - hx, cy + hy, cz + hz); glVertex3f(cx + hx, cy + hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz - hz); glVertex3f(cx - hx, cy + hy, cz - hz);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(cx - hx, cy - hy, cz - hz); glVertex3f(cx + hx, cy - hy, cz - hz);
    glVertex3f(cx + hx, cy - hy, cz + hz); glVertex3f(cx - hx, cy - hy, cz + hz);
    glEnd();
}

void SpongeBob::DrawBodyAndClothes()
{
    SetSBMat(0.98f, 0.90f, 0.14f, 12.0f);
    DrawBox(0.0f, 2.25f, 0.0f, 1.65f, 1.65f, 0.78f);

    SetSBMat(0.76f, 0.68f, 0.08f, 8.0f);
    float pores[4][3] = {
        { -0.62f, 2.82f, 0.40f },
        {  0.60f, 2.75f, 0.40f },
        { -0.60f, 1.72f, 0.40f },
        {  0.62f, 1.68f, 0.40f }
    };
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(pores[i][0], pores[i][1], pores[i][2]);
        gluDisk(quadric, 0.0f, 0.11f, 10, 1);
        glPopMatrix();
    }

    SetSBMat(0.96f, 0.96f, 0.96f, 14.0f);
    DrawBox(0.0f, 1.28f, 0.0f, 1.66f, 0.30f, 0.80f);

    SetSBMat(0.56f, 0.34f, 0.14f, 10.0f);
    DrawBox(0.0f, 0.95f, 0.0f, 1.66f, 0.42f, 0.80f);

    SetSBMat(0.12f, 0.12f, 0.12f, 20.0f);
    DrawBox(0.0f, 1.12f, 0.0f, 1.68f, 0.08f, 0.82f);

    SetSBMat(0.88f, 0.14f, 0.14f, 18.0f);
    DrawBox(0.0f, 1.26f, 0.42f, 0.22f, 0.22f, 0.06f);
    DrawBox(0.0f, 1.04f, 0.42f, 0.16f, 0.28f, 0.06f);
}

void SpongeBob::DrawFace()
{
    for (int s = -1; s <= 1; s += 2) {
        float ex = s * 0.34f;
        SetSBMat(0.98f, 0.98f, 0.98f, 28.0f);
        glPushMatrix();
        glTranslatef(ex, 2.45f, 0.38f);
        glScalef(0.28f, 0.32f, 0.14f);
        gluSphere(quadric, 1.0f, 14, 10);
        glPopMatrix();

        SetSBMat(0.16f, 0.60f, 0.92f, 36.0f);
        glPushMatrix();
        glTranslatef(ex, 2.44f, 0.50f);
        gluDisk(quadric, 0.0f, 0.13f, 12, 1);
        glPopMatrix();

        SetSBMat(0.05f, 0.05f, 0.05f, 40.0f);
        glPushMatrix();
        glTranslatef(ex, 2.44f, 0.51f);
        gluDisk(quadric, 0.0f, 0.065f, 10, 1);
        glPopMatrix();

        DrawBox(ex - 0.12f, 2.82f, 0.42f, 0.05f, 0.14f, 0.04f);
        DrawBox(ex, 2.85f, 0.42f, 0.05f, 0.15f, 0.04f);
        DrawBox(ex + 0.12f, 2.82f, 0.42f, 0.05f, 0.14f, 0.04f);
    }

    SetSBMat(0.98f, 0.88f, 0.12f, 14.0f);
    glPushMatrix();
    glTranslatef(0.0f, 2.22f, 0.38f);
    gluCylinder(quadric, 0.09f, 0.07f, 0.38f, 10, 1);
    glTranslatef(0.0f, 0.0f, 0.38f);
    gluSphere(quadric, 0.07f, 10, 8);
    glPopMatrix();

    SetSBMat(0.42f, 0.08f, 0.08f, 10.0f);
    DrawBox(0.0f, 1.88f, 0.40f, 0.72f, 0.12f, 0.04f);

    SetSBMat(0.98f, 0.98f, 0.98f, 22.0f);
    DrawBox(-0.11f, 1.84f, 0.42f, 0.14f, 0.16f, 0.05f);
    DrawBox(0.11f, 1.84f, 0.42f, 0.14f, 0.16f, 0.05f);

    SetSBMat(0.96f, 0.48f, 0.56f, 12.0f);
    glPushMatrix();
    glTranslatef(-0.50f, 2.02f, 0.41f);
    gluDisk(quadric, 0.0f, 0.10f, 10, 1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.50f, 2.02f, 0.41f);
    gluDisk(quadric, 0.0f, 0.10f, 10, 1);
    glPopMatrix();
}

void SpongeBob::DrawArmsAndLegs()
{
    SetSBMat(0.96f, 0.96f, 0.96f, 12.0f);
    DrawBox(-0.95f, 1.72f, 0.0f, 0.24f, 0.24f, 0.24f);
    SetSBMat(0.98f, 0.90f, 0.14f, 12.0f);
    DrawBox(-1.05f, 1.32f, 0.0f, 0.14f, 0.72f, 0.14f);
    glPushMatrix();
    glTranslatef(-1.05f, 0.92f, 0.0f);
    gluSphere(quadric, 0.13f, 10, 8);
    glPopMatrix();

    float wave = 22.0f * sinf(animTime * 3.8f);
    glPushMatrix();
    glTranslatef(0.86f, 1.72f, 0.0f);
    glRotatef(-125.0f + wave, 0.0f, 0.0f, 1.0f);
    SetSBMat(0.96f, 0.96f, 0.96f, 12.0f);
    DrawBox(0.0f, -0.10f, 0.0f, 0.24f, 0.24f, 0.24f);
    SetSBMat(0.98f, 0.90f, 0.14f, 12.0f);
    DrawBox(0.0f, -0.48f, 0.0f, 0.14f, 0.72f, 0.14f);
    glTranslatef(0.0f, -0.88f, 0.0f);
    gluSphere(quadric, 0.13f, 10, 8);
    glPopMatrix();

    for (int s = -1; s <= 1; s += 2) {
        float lx = s * 0.38f;
        SetSBMat(0.98f, 0.90f, 0.14f, 12.0f);
        DrawBox(lx, 0.56f, 0.0f, 0.16f, 0.42f, 0.16f);

        SetSBMat(0.96f, 0.96f, 0.96f, 12.0f);
        DrawBox(lx, 0.24f, 0.0f, 0.18f, 0.26f, 0.18f);

        SetSBMat(0.08f, 0.08f, 0.10f, 48.0f);
        DrawBox(lx, 0.09f, 0.14f, 0.28f, 0.18f, 0.52f);
    }
}

void SpongeBob::Draw()
{
    if (!visible) return;
    EnsureQuadric();
    if (quadric == nullptr) return;

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    float bob = 0.06f * sinf(animTime * 2.4f);
    glTranslatef(position[0], position[1] + bob, position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    glDisable(GL_TEXTURE_2D);

    DrawBodyAndClothes();
    DrawFace();
    DrawArmsAndLegs();

    glPopMatrix();
    glPopAttrib();
}