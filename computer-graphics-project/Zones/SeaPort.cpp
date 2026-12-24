#include "SeaPort.h"
#include <cmath>

static void SetPortMat(float r, float g, float b, float shininess = 12.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.14f, 0.12f, 0.10f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

SeaPort::SeaPort()
    : quadric(nullptr),
    animTime(0.0f),
    submarine(-5.8f, -0.35f, 4.8f)
{
    // نقل الميناء والبحر للجهة المقابلة (+X) مع دوران +90 درجة حول Y
    SetPosition(44.0f, 0.0f, 4.0f);
    SetRotation(0.0f, 90.0f, 0.0f);
    submarine.SetRotation(0.0f, 90.0f, 0.0f);
}

SeaPort::SeaPort(const SeaPort& other)
    : Object3D(other), quadric(nullptr), animTime(other.animTime), submarine(other.submarine)
{
}

SeaPort& SeaPort::operator=(const SeaPort& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        animTime = other.animTime;
        submarine = other.submarine;
    }
    return *this;
}

SeaPort::~SeaPort()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void SeaPort::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void SeaPort::Init()
{
    EnsureQuadric();
    submarine.Init();
}

void SeaPort::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    animTime += deltaTime;
    submarine.Update(deltaTime);
}

void SeaPort::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

void SeaPort::DrawWaterBasin()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat wAmb[] = { 0.12f, 0.44f, 0.62f, 0.72f };
    GLfloat wDiff[] = { 0.18f, 0.64f, 0.84f, 0.72f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, wAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, wDiff);
    glColor4f(0.18f, 0.64f, 0.84f, 0.72f);

    // حوض ماء واسع ممتد على كامل الجهة المقابلة (+X) بمحاذاة البيوت والحديقة
    DrawBox(0.0f, -0.85f, 18.0f, 140.0f, 0.12f, 40.0f);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void SeaPort::DrawPierNetwork()
{
    // 1. الممشى الخشبي الرئيسي بمحاذاة الشاطئ (يصل بين جانب البيوت وجانب الحديقة)
    SetPortMat(0.56f, 0.36f, 0.18f, 10.0f);
    DrawBox(0.0f, 0.25f, -1.5f, 34.0f, 0.30f, 4.2f);

    // 2. ثلاثة أرصفة متوازية تمتد فوق سطح الماء المنخفض
    float pierX[3] = { -11.5f, 0.0f, 11.5f };
    for (int i = 0; i < 3; i++) {
        DrawBox(pierX[i], 0.25f, 5.2f, 3.6f, 0.30f, 10.2f);
    }

    // 3. أعمدة خشبية حاملة تنزل حتى قاع البحر (-3.2f)
    SetPortMat(0.40f, 0.26f, 0.14f, 8.0f);
    float postX[6] = { -13.0f, -9.8f, -1.6f, 1.6f, 9.8f, 13.0f };
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 2; j++) {
            float pz = (j == 0) ? -3.0f : 9.6f;
            glPushMatrix();
            glTranslatef(postX[i], -3.2f, pz);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            gluCylinder(quadric, 0.28f, 0.24f, 4.4f, 10, 1);
            glTranslatef(0.0f, 0.0f, 4.4f);
            gluDisk(quadric, 0.0f, 0.24f, 10, 1);
            glPopMatrix();
        }
    }
}

void SeaPort::DrawBarrelBooth(float cx, float cz)
{
    glPushMatrix();
    glTranslatef(cx, 0.38f, cz);

    SetPortMat(0.54f, 0.32f, 0.16f, 12.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 1.55f, 1.65f, 2.6f, 16, 1);
    glTranslatef(0.0f, 0.0f, 2.6f);
    gluDisk(quadric, 0.0f, 1.65f, 16, 1);
    glPopMatrix();

    SetPortMat(0.28f, 0.32f, 0.36f, 36.0f);
    for (int i = 0; i < 2; i++) {
        glPushMatrix();
        glTranslatef(0.0f, 0.55f + i * 1.45f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, 1.67f, 1.67f, 0.16f, 16, 1);
        glPopMatrix();
    }

    SetPortMat(0.22f, 0.54f, 0.86f, 16.0f);
    DrawBox(0.0f, 2.90f, 0.45f, 3.6f, 0.24f, 2.8f);
    SetPortMat(0.94f, 0.96f, 0.98f, 16.0f);
    DrawBox(-0.9f, 3.04f, 0.45f, 0.65f, 0.08f, 2.84f);
    DrawBox(0.9f, 3.04f, 0.45f, 0.65f, 0.08f, 2.84f);

    glPopMatrix();
}

void SeaPort::DrawCraneFrame(float cx, float cz)
{
    glPushMatrix();
    glTranslatef(cx, 0.38f, cz);

    SetPortMat(0.38f, 0.44f, 0.52f, 36.0f);
    DrawBox(-1.6f, 2.2f, 0.0f, 0.28f, 4.4f, 0.28f);
    DrawBox(1.6f, 2.2f, 0.0f, 0.28f, 4.4f, 0.28f);
    DrawBox(0.0f, 4.4f, 0.0f, 3.6f, 0.30f, 0.32f);

    SetPortMat(0.76f, 0.64f, 0.42f, 10.0f);
    DrawBox(0.0f, 3.1f, 0.0f, 0.08f, 2.4f, 0.08f);
    DrawBox(0.0f, 1.9f, 0.0f, 1.8f, 0.14f, 1.8f);

    glPopMatrix();
}

void SeaPort::DrawBuoy(float cx, float cz, float r, float g, float b, float phase)
{
    float bob = 0.14f * sinf(animTime * 2.0f + phase);
    glPushMatrix();
    glTranslatef(cx, -0.78f + bob, cz);

    SetPortMat(r, g, b, 24.0f);
    gluSphere(quadric, 0.55f, 12, 10);

    SetPortMat(0.95f, 0.95f, 0.95f, 20.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.10f, 0.06f, 0.95f, 8, 1);
    glPopMatrix();

    glPopMatrix();
}

void SeaPort::Draw()
{
    if (!visible) return;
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

    glDisable(GL_TEXTURE_2D);

    DrawPierNetwork();
    DrawBarrelBooth(-11.5f, -1.5f);
    DrawCraneFrame(5.8f, -1.5f);
    submarine.Draw();

    DrawBuoy(-15.0f, 11.2f, 0.94f, 0.78f, 0.18f, 0.0f);
    DrawBuoy(-3.0f, 12.6f, 0.92f, 0.24f, 0.20f, 1.4f);
    DrawBuoy(7.5f, 11.8f, 0.94f, 0.78f, 0.18f, 2.7f);
    DrawBuoy(14.5f, 10.6f, 0.92f, 0.24f, 0.20f, 4.1f);

    DrawWaterBasin();

    glPopMatrix();
    glPopAttrib();
}