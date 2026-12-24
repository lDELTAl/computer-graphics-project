#include "Submarine.h"
#include <cmath>

static void SetSubMat(float r, float g, float b, float shininess = 32.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.45f, 0.45f, 0.35f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

Submarine::Submarine()
    : quadric(nullptr), animTime(0.0f), baseY(1.4f)
{
}

Submarine::Submarine(float px, float py, float pz)
    : quadric(nullptr), animTime(0.0f), baseY(py)
{
    SetPosition(px, py, pz);
}

Submarine::Submarine(const Submarine& other)
    : Object3D(other), quadric(nullptr), animTime(other.animTime), baseY(other.baseY)
{
}

Submarine& Submarine::operator=(const Submarine& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        animTime = other.animTime;
        baseY = other.baseY;
    }
    return *this;
}

Submarine::~Submarine()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Submarine::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Submarine::Init()
{
    EnsureQuadric();
    baseY = position[1];
}

void Submarine::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    animTime += deltaTime;
    position[1] = baseY + 0.18f * sinf(animTime * 1.4f);
}

void Submarine::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

void Submarine::Draw()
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

    // الجسم الأصفر البيضوي للغواصة
    SetSubMat(0.95f, 0.78f, 0.14f, 36.0f);
    glPushMatrix();
    glScalef(1.55f, 1.45f, 3.8f);
    gluSphere(quadric, 1.0f, 20, 14);
    glPopMatrix();

    // برج القيادة العلوي + المنظار
    SetSubMat(0.90f, 0.68f, 0.10f, 32.0f);
    glPushMatrix();
    glTranslatef(0.0f, 1.15f, -0.4f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.65f, 0.58f, 1.25f, 14, 1);
    glTranslatef(0.0f, 0.0f, 1.25f);
    gluDisk(quadric, 0.0f, 0.58f, 14, 1);
    glPopMatrix();

    SetSubMat(0.32f, 0.36f, 0.42f, 48.0f);
    glPushMatrix();
    glTranslatef(0.0f, 2.35f, -0.4f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.10f, 0.10f, 0.85f, 8, 1);
    glPopMatrix();

    // المروحة الخلفية الدوّارة
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 3.85f);
    glRotatef(animTime * 180.0f, 0.0f, 0.0f, 1.0f);
    gluSphere(quadric, 0.24f, 10, 8);
    DrawBox(0.0f, 0.0f, 0.0f, 1.7f, 0.22f, 0.08f);
    DrawBox(0.0f, 0.0f, 0.0f, 0.22f, 1.7f, 0.08f);
    glPopMatrix();

    // نافذتان دائريتان مضيئتان على الجانبين
    GLfloat wDiff[] = { 0.45f, 0.88f, 1.00f, 1.0f };
    GLfloat wEmit[] = { 0.22f, 0.46f, 0.58f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, wDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, wEmit);
    glColor3f(0.45f, 0.88f, 1.00f);

    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(side * 1.48f, 0.25f, -0.6f);
        glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
        gluDisk(quadric, 0.0f, 0.36f, 14, 1);
        glPopMatrix();
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);

    glPopMatrix();
    glPopAttrib();
}