#include "Chair.h"
#include <cmath>

static void ChairBox(float cx, float cy, float cz, float sx, float sy, float sz)
{
    float hx = sx * 0.5f, hy = sy * 0.5f, hz = sz * 0.5f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(cx - hx, cy - hy, cz + hz);
    glVertex3f(cx + hx, cy - hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz + hz);
    glVertex3f(cx - hx, cy + hy, cz + hz);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(cx + hx, cy - hy, cz - hz);
    glVertex3f(cx - hx, cy - hy, cz - hz);
    glVertex3f(cx - hx, cy + hy, cz - hz);
    glVertex3f(cx + hx, cy + hy, cz - hz);

    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(cx + hx, cy - hy, cz + hz);
    glVertex3f(cx + hx, cy - hy, cz - hz);
    glVertex3f(cx + hx, cy + hy, cz - hz);
    glVertex3f(cx + hx, cy + hy, cz + hz);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(cx - hx, cy - hy, cz - hz);
    glVertex3f(cx - hx, cy - hy, cz + hz);
    glVertex3f(cx - hx, cy + hy, cz + hz);
    glVertex3f(cx - hx, cy + hy, cz - hz);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(cx - hx, cy + hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz - hz);
    glVertex3f(cx - hx, cy + hy, cz - hz);

    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(cx - hx, cy - hy, cz - hz);
    glVertex3f(cx + hx, cy - hy, cz - hz);
    glVertex3f(cx + hx, cy - hy, cz + hz);
    glVertex3f(cx - hx, cy - hy, cz + hz);
    glEnd();
}

static void SetChairMat(float r, float g, float b, float shininess = 14.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.16f, 0.15f, 0.14f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

Chair::Chair()
    : style(CHAIR_WOOD), seatWidth(0.68f), seatDepth(0.66f),
    seatHeight(0.62f), backHeight(0.76f),
    colorR(0.56f), colorG(0.36f), colorB(0.18f),
    cushionR(0.86f), cushionG(0.28f), cushionB(0.24f),
    quadric(nullptr)
{
}

Chair::Chair(float px, float py, float pz, int chairStyle, float sHeight)
    : style(chairStyle), seatWidth(0.68f), seatDepth(0.66f),
    seatHeight(sHeight), backHeight(0.76f),
    colorR(0.56f), colorG(0.36f), colorB(0.18f),
    cushionR(0.86f), cushionG(0.28f), cushionB(0.24f),
    quadric(nullptr)
{
    SetPosition(px, py, pz);
    if (chairStyle == CHAIR_ARMCHAIR) {
        seatWidth = 1.25f;
        seatDepth = 1.05f;
        seatHeight = 0.56f;
        backHeight = 0.92f;
        colorR = 0.22f; colorG = 0.50f; colorB = 0.68f;
        cushionR = 0.30f; cushionG = 0.66f; cushionB = 0.82f;
    }
    else if (chairStyle == CHAIR_STOOL) {
        seatWidth = 0.62f;
        seatDepth = 0.62f;
    }
}

Chair::Chair(const Chair& other)
    : Object3D(other),
    style(other.style), seatWidth(other.seatWidth), seatDepth(other.seatDepth),
    seatHeight(other.seatHeight), backHeight(other.backHeight),
    colorR(other.colorR), colorG(other.colorG), colorB(other.colorB),
    cushionR(other.cushionR), cushionG(other.cushionG), cushionB(other.cushionB),
    quadric(nullptr)
{
}

Chair& Chair::operator=(const Chair& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        style = other.style;
        seatWidth = other.seatWidth;
        seatDepth = other.seatDepth;
        seatHeight = other.seatHeight;
        backHeight = other.backHeight;
        colorR = other.colorR; colorG = other.colorG; colorB = other.colorB;
        cushionR = other.cushionR; cushionG = other.cushionG; cushionB = other.cushionB;
    }
    return *this;
}

Chair::~Chair()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Chair::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Chair::Init() { EnsureQuadric(); }
void Chair::Update(float) {}

float Chair::GetCollisionRadius() const
{
    float maxXZ = (scale[0] > scale[2]) ? scale[0] : scale[2];
    float r = (seatWidth > seatDepth) ? seatWidth : seatDepth;
    return r * 0.5f * maxXZ;
}

void Chair::DrawWoodChair()
{
    float legW = 0.08f;
    float seatThick = 0.08f;
    float ox = seatWidth * 0.5f - legW * 0.7f;
    float oz = seatDepth * 0.5f - legW * 0.7f;

    SetChairMat(colorR, colorG, colorB, 16.0f);
    // الأرجل الأمامية
    ChairBox(-ox, (seatHeight - seatThick) * 0.5f, oz, legW, seatHeight - seatThick, legW);
    ChairBox(ox, (seatHeight - seatThick) * 0.5f, oz, legW, seatHeight - seatThick, legW);

    // الأعمدة الخلفية ممتدة للأعلى لتشكيل الظهر
    float postH = seatHeight + backHeight;
    ChairBox(-ox, postH * 0.5f, -oz, legW, postH, legW);
    ChairBox(ox, postH * 0.5f, -oz, legW, postH, legW);

    // العوارض السفلية + لوحا الظهر
    ChairBox(0.0f, seatHeight * 0.35f, oz, seatWidth - legW * 1.4f, 0.05f, 0.05f);
    ChairBox(-ox, seatHeight * 0.35f, 0.0f, 0.05f, 0.05f, seatDepth - legW * 1.4f);
    ChairBox(ox, seatHeight * 0.35f, 0.0f, 0.05f, 0.05f, seatDepth - legW * 1.4f);

    ChairBox(0.0f, seatHeight + backHeight * 0.42f, -oz, seatWidth - legW, 0.14f, 0.06f);
    ChairBox(0.0f, seatHeight + backHeight * 0.85f, -oz, seatWidth - legW, 0.16f, 0.06f);

    // المقعد مع وسادة ملوّنة رقيقة
    ChairBox(0.0f, seatHeight - seatThick * 0.5f, 0.0f, seatWidth, seatThick, seatDepth);
    SetChairMat(cushionR, cushionG, cushionB, 8.0f);
    ChairBox(0.0f, seatHeight + 0.025f, 0.02f, seatWidth * 0.88f, 0.05f, seatDepth * 0.88f);
}

void Chair::DrawStool()
{
    float topR = seatWidth * 0.5f;
    float baseH = seatHeight - 0.10f;

    // جسم البرميل الخشبي للكرسي الدائري
    SetChairMat(colorR, colorG, colorB, 14.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluCylinder(quadric, topR * 0.72f, topR * 0.88f, baseH * 0.5f, 14, 1);
    glTranslatef(0.0f, 0.0f, baseH * 0.5f);
    gluCylinder(quadric, topR * 0.88f, topR * 0.76f, baseH * 0.5f, 14, 1);
    glPopMatrix();

    // طوق حديدي حول الوسط
    SetChairMat(0.28f, 0.30f, 0.34f, 40.0f);
    glPushMatrix();
    glTranslatef(0.0f, baseH * 0.45f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, topR * 0.90f, topR * 0.90f, 0.06f, 14, 1);
    glPopMatrix();

    // وسادة المقعد العلوية الدائرية
    SetChairMat(cushionR, cushionG, cushionB, 12.0f);
    glPushMatrix();
    glTranslatef(0.0f, baseH, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluCylinder(quadric, topR, topR, 0.10f, 16, 1);
    glTranslatef(0.0f, 0.0f, 0.10f);
    gluDisk(quadric, 0.0f, topR, 16, 1);
    glPopMatrix();
}

void Chair::DrawArmchair()
{
    float armW = 0.22f;
    float baseH = seatHeight - 0.16f;
    float innerW = seatWidth - armW * 2.0f;

    // الهيكل السفلي والمساند الجانبية والظهر
    SetChairMat(colorR, colorG, colorB, 10.0f);
    ChairBox(0.0f, baseH * 0.5f, 0.0f, seatWidth, baseH, seatDepth);
    ChairBox(-seatWidth * 0.5f + armW * 0.5f, seatHeight + 0.12f, 0.02f, armW, 0.34f, seatDepth * 0.92f);
    ChairBox(seatWidth * 0.5f - armW * 0.5f, seatHeight + 0.12f, 0.02f, armW, 0.34f, seatDepth * 0.92f);
    ChairBox(0.0f, seatHeight + backHeight * 0.5f, -seatDepth * 0.5f + 0.15f, seatWidth, backHeight, 0.28f);

    // وسادتا الجلوس والظهر
    SetChairMat(cushionR, cushionG, cushionB, 6.0f);
    ChairBox(0.0f, baseH + 0.10f, 0.08f, innerW - 0.02f, 0.20f, seatDepth - 0.24f);
    ChairBox(0.0f, seatHeight + backHeight * 0.48f, -seatDepth * 0.5f + 0.32f, innerW, backHeight * 0.80f, 0.16f);
}

void Chair::Draw()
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

    if (style == CHAIR_STOOL)         DrawStool();
    else if (style == CHAIR_ARMCHAIR) DrawArmchair();
    else                              DrawWoodChair();

    glPopMatrix();
    glPopAttrib();
}