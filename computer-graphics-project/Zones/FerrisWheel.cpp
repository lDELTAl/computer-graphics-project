#include "FerrisWheel.h"
#include <cmath>

static const float FW_PI = 3.14159265f;

static void SetFWMat(float r, float g, float b, float shininess = 24.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.30f, 0.30f, 0.30f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

FerrisWheel::FerrisWheel()
    : quadric(nullptr),
    animTime(0.0f),
    wheelAngle(0.0f),
    spinning(false)
{
    // ›Ì «·“«ÊÌ… «·Ã‰Ê»Ì… «·€—»Ì… »Ì‰ «·„ÿ⁄„ (-X) Ê«·ÕœÌﬁ… (+Z)
    SetPosition(-38.0f, 0.0f, 34.0f);
    SetRotation(0.0f, 45.0f, 0.0f);
}

FerrisWheel::FerrisWheel(const FerrisWheel& other)
    : Object3D(other),
    quadric(nullptr),
    animTime(other.animTime),
    wheelAngle(other.wheelAngle),
    spinning(other.spinning)
{
}

FerrisWheel& FerrisWheel::operator=(const FerrisWheel& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        animTime = other.animTime;
        wheelAngle = other.wheelAngle;
        spinning = other.spinning;
    }
    return *this;
}

FerrisWheel::~FerrisWheel()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void FerrisWheel::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void FerrisWheel::Init()
{
    EnsureQuadric();
}

void FerrisWheel::ToggleSpin()
{
    spinning = !spinning;
}

void FerrisWheel::SetSpinning(bool spin)
{
    spinning = spin;
}

bool FerrisWheel::IsSpinning() const
{
    return spinning;
}

void FerrisWheel::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    animTime += deltaTime;
    if (spinning) {
        wheelAngle += 32.0f * deltaTime; // ”—⁄… œÊ—«‰ ‰«⁄„… (œ—Ã…/À«‰Ì…)
        if (wheelAngle >= 360.0f) wheelAngle -= 360.0f;
    }
}

void FerrisWheel::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

void FerrisWheel::DrawSupportFrame()
{
    // «·ﬁ«⁄œ… «·Œ—”«‰Ì…  Õ  «·⁄Ã·…
    SetFWMat(0.46f, 0.48f, 0.54f, 10.0f);
    DrawBox(0.0f, 0.30f, 0.0f, 11.0f, 0.60f, 7.6f);

    // œ⁄«„ «‰ „«∆· «‰ ⁄·Ï ‘ﬂ· A „‰ «·√„«„ Ê«·Œ·› (ÕÊ· „ÕÊ— «·œÊ—«‰ Z)
    SetFWMat(0.24f, 0.52f, 0.84f, 28.0f);
    for (int side = -1; side <= 1; side += 2) {
        float sz = side * 2.2f;

        glPushMatrix();
        glTranslatef(-2.6f, 4.9f, sz);
        glRotatef(-25.0f, 0.0f, 0.0f, 1.0f);
        DrawBox(0.0f, 0.0f, 0.0f, 0.50f, 10.2f, 0.48f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(2.6f, 4.9f, sz);
        glRotatef(25.0f, 0.0f, 0.0f, 1.0f);
        DrawBox(0.0f, 0.0f, 0.0f, 0.50f, 10.2f, 0.48f);
        glPopMatrix();
    }

    // «·„ÕÊ— «·„—ﬂ“Ì «·„⁄œ‰Ì
    SetFWMat(0.86f, 0.88f, 0.92f, 42.0f);
    glPushMatrix();
    glTranslatef(0.0f, 9.2f, -2.6f);
    gluCylinder(quadric, 0.42f, 0.42f, 5.2f, 14, 1);
    glPopMatrix();
}

void FerrisWheel::DrawWheelAndGondolas()
{
    const float radius = 6.8f;
    const int numSpokes = 8;

    float gondolaColors[8][3] = {
        { 0.94f, 0.24f, 0.22f }, // √Õ„—
        { 0.98f, 0.78f, 0.14f }, // √’›—
        { 0.20f, 0.72f, 0.94f }, // √“—ﬁ
        { 0.26f, 0.84f, 0.42f }, // √Œ÷—
        { 0.96f, 0.42f, 0.70f }, // Ê—œÌ
        { 0.98f, 0.54f, 0.16f }, // »— ﬁ«·Ì
        { 0.66f, 0.34f, 0.94f }, // »‰›”ÃÌ
        { 0.22f, 0.88f, 0.82f }  //  —ﬂÊ«“
    };

    glPushMatrix();
    glTranslatef(0.0f, 9.2f, 0.0f);
    glRotatef(wheelAngle, 0.0f, 0.0f, 1.0f);

    // 1. «·√–—⁄ «·‘⁄«⁄Ì… + ·„»«  «·“Ì‰… + «·⁄—»« 
    for (int i = 0; i < numSpokes; i++) {
        float angleDeg = (360.0f / numSpokes) * i;
        float rad = angleDeg * (FW_PI / 180.0f);
        float gx = cosf(rad) * radius;
        float gy = sinf(rad) * radius;

        // «·–—«⁄ «·„“œÊÃ… (√„«„Ì ÊŒ·›Ì)
        SetFWMat(0.92f, 0.94f, 0.96f, 32.0f);
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);
            DrawBox(radius * 0.5f, 0.0f, s * 1.45f, radius, 0.22f, 0.22f);
            glPopMatrix();
        }

        // ⁄«—÷… ⁄—÷Ì… »Ì‰ «·Õ·ﬁ Ì‰ ⁄‰œ ﬂ· ⁄—»…
        SetFWMat(0.32f, 0.36f, 0.42f, 36.0f);
        glPushMatrix();
        glTranslatef(gx, gy, -1.55f);
        gluCylinder(quadric, 0.14f, 0.14f, 3.1f, 8, 1);
        glPopMatrix();

        // ·„»… “Ì‰… „ ÊÂÃ… ⁄‰œ ÿ—› ﬂ· –—«⁄
        GLfloat lEmit[] = { gondolaColors[i][0] * 0.85f, gondolaColors[i][1] * 0.85f, gondolaColors[i][2] * 0.85f, 1.0f };
        GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, lEmit);
        glColor3f(gondolaColors[i][0], gondolaColors[i][1], gondolaColors[i][2]);
        glPushMatrix();
        glTranslatef(gx, gy, 1.68f);
        gluSphere(quadric, 0.24f, 10, 8);
        glPopMatrix();
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);

        // «·⁄—»… (Gondola) ó ‰⁄ﬂ” œÊ—«‰ «·⁄Ã·… · »ﬁÏ «·⁄—»«  „⁄œÊ·… ⁄„ÊœÌ« œ«∆„«
        glPushMatrix();
        glTranslatef(gx, gy, 0.0f);
        glRotatef(-wheelAngle, 0.0f, 0.0f, 1.0f);

        SetFWMat(gondolaColors[i][0], gondolaColors[i][1], gondolaColors[i][2], 22.0f);
        DrawBox(0.0f, -1.15f, 0.0f, 1.45f, 1.15f, 1.85f); // Ã”„ «·⁄—»…
        SetFWMat(0.96f, 0.96f, 0.98f, 18.0f);
        DrawBox(0.0f, -0.35f, 0.0f, 1.55f, 0.18f, 1.95f); // ”ﬁ› «·⁄—»…
        DrawBox(0.0f, -0.75f, 0.0f, 0.14f, 0.72f, 0.14f); // ﬁ÷Ì» «· ⁄·Ìﬁ

        glPopMatrix();
    }

    // 2. «·≈ÿ«— «·œ«∆—Ì «·Œ«—ÃÌ ··⁄Ã·… (Õ·ﬁ«  „“œÊÃ…)
    SetFWMat(0.96f, 0.76f, 0.18f, 28.0f);
    const int ringSegs = 24;
    for (int s = -1; s <= 1; s += 2) {
        float rz = s * 1.45f;
        for (int i = 0; i < ringSegs; i++) {
            float a0 = 2.0f * FW_PI * ((float)i / ringSegs);
            float a1 = 2.0f * FW_PI * ((float)(i + 1) / ringSegs);
            float mx = cosf((a0 + a1) * 0.5f) * radius;
            float my = sinf((a0 + a1) * 0.5f) * radius;
            float rot = ((a0 + a1) * 0.5f) * (180.0f / FW_PI);

            glPushMatrix();
            glTranslatef(mx, my, rz);
            glRotatef(rot + 90.0f, 0.0f, 0.0f, 1.0f);
            DrawBox(0.0f, 0.0f, 0.0f, 1.95f, 0.30f, 0.28f);
            glPopMatrix();
        }
    }

    glPopMatrix();
}

void FerrisWheel::Draw()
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

    DrawSupportFrame();
    DrawWheelAndGondolas();

    glPopMatrix();
    glPopAttrib();
}