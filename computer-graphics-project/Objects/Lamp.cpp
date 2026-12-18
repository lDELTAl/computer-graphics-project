#include "Lamp.h"
#include <cmath>

static void SetLampMetal(float r, float g, float b)
{
    GLfloat amb[] = { r * 0.45f, g * 0.45f, b * 0.45f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.45f, 0.45f, 0.45f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 40);
    glColor3f(r, g, b);
}

Lamp::Lamp()
    : style(LAMP_STREET), isOn(true), poleHeight(4.2f),
    colorR(1.0f), colorG(0.88f), colorB(0.48f),
    bodyR(0.20f), bodyG(0.28f), bodyB(0.32f),
    lightIndex(-1), quadric(nullptr), animTime(0.0f)
{
}

Lamp::Lamp(float px, float py, float pz, int lampStyle, float height,
    float r, float g, float b)
    : style(lampStyle), isOn(true), poleHeight(height),
    colorR(r), colorG(g), colorB(b),
    bodyR(0.20f), bodyG(0.28f), bodyB(0.32f),
    lightIndex(-1), quadric(nullptr), animTime(0.0f)
{
    SetPosition(px, py, pz);
    if (lampStyle == LAMP_TABLE) {
        bodyR = 0.72f; bodyG = 0.56f; bodyB = 0.24f;
    }
    else if (lampStyle == LAMP_CEILING) {
        bodyR = 0.28f; bodyG = 0.30f; bodyB = 0.34f;
    }
}

Lamp::Lamp(const Lamp& other)
    : Object3D(other),
    style(other.style), isOn(other.isOn), poleHeight(other.poleHeight),
    colorR(other.colorR), colorG(other.colorG), colorB(other.colorB),
    bodyR(other.bodyR), bodyG(other.bodyG), bodyB(other.bodyB),
    lightIndex(other.lightIndex), quadric(nullptr), animTime(other.animTime)
{
}

Lamp& Lamp::operator=(const Lamp& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        style = other.style;
        isOn = other.isOn;
        poleHeight = other.poleHeight;
        colorR = other.colorR; colorG = other.colorG; colorB = other.colorB;
        bodyR = other.bodyR; bodyG = other.bodyG; bodyB = other.bodyB;
        lightIndex = other.lightIndex;
        animTime = other.animTime;
    }
    return *this;
}

Lamp::~Lamp()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Lamp::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Lamp::Init()
{
    EnsureQuadric();
}

void Lamp::SetOn(bool on) { isOn = on; }
bool Lamp::IsOn() const { return isOn; }
void Lamp::SetLightIndex(int glLightEnum) { lightIndex = glLightEnum; }
void Lamp::OnInteraction() { isOn = !isOn; }

void Lamp::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;
    animTime += deltaTime;
}

float Lamp::GetCollisionRadius() const
{
    if (style == LAMP_CEILING) return 0.0f;
    float maxXZ = (scale[0] > scale[2]) ? scale[0] : scale[2];
    return ((style == LAMP_STREET) ? 0.32f : 0.22f) * maxXZ;
}

void Lamp::ApplyLight() const
{
    if (lightIndex < GL_LIGHT0 || lightIndex > GL_LIGHT7) return;

    if (!visible || !isOn) {
        glDisable(lightIndex);
        return;
    }

    float ly = poleHeight - 0.10f;
    if (style == LAMP_TABLE)   ly = poleHeight * 0.78f;
    if (style == LAMP_CEILING) ly = -poleHeight + 0.15f;

    float pulse = 0.92f + 0.08f * sinf(animTime * 2.4f);
    GLfloat lPos[] = { position[0], position[1] + ly * scale[1], position[2], 1.0f };
    GLfloat lAmb[] = { colorR * 0.08f, colorG * 0.08f, colorB * 0.08f, 1.0f };
    GLfloat lDiff[] = { colorR * 0.85f * pulse, colorG * 0.85f * pulse, colorB * 0.85f * pulse, 1.0f };
    GLfloat lSpec[] = { colorR * 0.50f, colorG * 0.50f, colorB * 0.50f, 1.0f };

    glEnable(lightIndex);
    glLightfv(lightIndex, GL_POSITION, lPos);
    glLightfv(lightIndex, GL_AMBIENT, lAmb);
    glLightfv(lightIndex, GL_DIFFUSE, lDiff);
    glLightfv(lightIndex, GL_SPECULAR, lSpec);
    glLightf(lightIndex, GL_LINEAR_ATTENUATION, 0.08f);
    glLightf(lightIndex, GL_QUADRATIC_ATTENUATION, 0.015f);
}

void Lamp::DrawStreetLamp(float pulse)
{
    SetLampMetal(bodyR, bodyG, bodyB);

    // قاعدة العمود
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.34f, 0.24f, 0.32f, 12, 1);
    glTranslatef(0.0f, 0.0f, 0.32f);
    gluDisk(quadric, 0.0f, 0.24f, 12, 1);

    // ساق العمود
    gluCylinder(quadric, 0.12f, 0.08f, poleHeight - 0.52f, 12, 1);

    // صحن حمل الفانوس
    glTranslatef(0.0f, 0.0f, poleHeight - 0.52f);
    gluCylinder(quadric, 0.10f, 0.34f, 0.18f, 14, 1);
    glTranslatef(0.0f, 0.0f, 0.18f);
    gluDisk(quadric, 0.0f, 0.34f, 14, 1);
    glPopMatrix();

    // قبعة الفانوس العلوية
    glPushMatrix();
    glTranslatef(0.0f, poleHeight + 0.34f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.42f, 0.04f, 0.34f, 14, 1);
    gluDisk(quadric, 0.0f, 0.42f, 14, 1);
    glPopMatrix();

    // قلب الإضاءة داخل الفانوس
    GLfloat bulbAmb[] = { colorR * 0.3f, colorG * 0.3f, colorB * 0.3f, 1.0f };
    GLfloat bulbDiff[] = { colorR, colorG, colorB, 1.0f };
    GLfloat bulbEmit[] = { colorR * 0.90f * pulse, colorG * 0.90f * pulse, colorB * 0.90f * pulse, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, bulbAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, bulbDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, bulbEmit);
    glColor3f(colorR, colorG, colorB);

    glPushMatrix();
    glTranslatef(0.0f, poleHeight + 0.14f, 0.0f);
    gluSphere(quadric, 0.18, 12, 10);
    glPopMatrix();

    // غطاء الفانوس الزجاجي الشفاف
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat glassDiff[] = { 0.85f, 0.95f, 1.00f, 0.38f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glassDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glassDiff);
    glColor4f(0.85f, 0.95f, 1.00f, 0.38f);

    glPushMatrix();
    glTranslatef(0.0f, poleHeight - 0.02f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.28f, 0.32f, 0.38f, 14, 1);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Lamp::DrawTableLamp(float pulse)
{
    SetLampMetal(bodyR, bodyG, bodyB);

    // قاعدة وساق الأباجورة
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, poleHeight * 0.28f, poleHeight * 0.22f, poleHeight * 0.09f, 14, 1);
    glTranslatef(0.0f, 0.0f, poleHeight * 0.09f);
    gluDisk(quadric, 0.0f, poleHeight * 0.22f, 14, 1);
    gluCylinder(quadric, poleHeight * 0.06f, poleHeight * 0.045f, poleHeight * 0.62f, 10, 1);
    glPopMatrix();

    // المصباح الداخلي
    GLfloat bulbEmit[] = { colorR * 0.90f * pulse, colorG * 0.90f * pulse, colorB * 0.90f * pulse, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, bulbEmit);
    glColor3f(colorR, colorG, colorB);

    glPushMatrix();
    glTranslatef(0.0f, poleHeight * 0.72f, 0.0f);
    gluSphere(quadric, poleHeight * 0.14, 10, 8);
    glPopMatrix();

    // مظلّة الأباجورة الشفافة
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat shadeDiff[] = { colorR, colorG, colorB, 0.78f };
    GLfloat shadeEmit[] = { colorR * 0.45f * pulse, colorG * 0.45f * pulse, colorB * 0.45f * pulse, 0.78f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, shadeDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, shadeDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, shadeEmit);
    glColor4f(colorR, colorG, colorB, 0.78f);

    glPushMatrix();
    glTranslatef(0.0f, poleHeight * 0.60f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, poleHeight * 0.38f, poleHeight * 0.20f, poleHeight * 0.40f, 16, 1);
    glPopMatrix();

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Lamp::DrawCeilingLamp(float pulse)
{
    SetLampMetal(bodyR, bodyG, bodyB);

    // قاعدة السقف + السلك المعلّق للأسفل
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.18f, 0.10f, 0.10f, 12, 1);
    gluCylinder(quadric, 0.03f, 0.03f, poleHeight - 0.28f, 8, 1);

    // غطاء المصباح المعدني
    glTranslatef(0.0f, 0.0f, poleHeight - 0.34f);
    gluCylinder(quadric, 0.10f, 0.44f, 0.24f, 16, 1);
    glPopMatrix();

    // الكرة المضيئة أسفل الغطاء
    GLfloat bulbDiff[] = { colorR, colorG, colorB, 1.0f };
    GLfloat bulbEmit[] = { colorR * 0.95f * pulse, colorG * 0.95f * pulse, colorB * 0.95f * pulse, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, bulbDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, bulbDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, bulbEmit);
    glColor3f(colorR, colorG, colorB);

    glPushMatrix();
    glTranslatef(0.0f, -poleHeight + 0.04f, 0.0f);
    gluSphere(quadric, 0.20, 12, 10);
    glPopMatrix();

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
}

void Lamp::Draw()
{
    if (!visible) return;
    EnsureQuadric();
    if (quadric == nullptr) return;

    float pulse = isOn ? (0.90f + 0.10f * sinf(animTime * 2.4f)) : 0.0f;

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glTranslatef(position[0], position[1], position[2]);
    glRotatef(rotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(rotation[1], 0.0f, 1.0f, 0.0f);
    glRotatef(rotation[2], 0.0f, 0.0f, 1.0f);
    glScalef(scale[0], scale[1], scale[2]);

    glDisable(GL_TEXTURE_2D);

    if (style == LAMP_TABLE)        DrawTableLamp(pulse);
    else if (style == LAMP_CEILING) DrawCeilingLamp(pulse);
    else                            DrawStreetLamp(pulse);

    glPopMatrix();
    glPopAttrib();
}