#include "Door.h"
#include <cmath>

static const float DR_PI = 3.14159265f;

static void DoorBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

static void SetDoorMaterial(float r, float g, float b, float shininess = 18.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.25f, 0.25f, 0.25f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

Door::Door()
    : style(DOOR_PORTHOLE), width(1.6f), height(2.6f), thickness(0.14f),
    isOpen(false), openAngle(0.0f), targetAngle(0.0f), openSpeed(120.0f),
    colorR(0.32f), colorG(0.50f), colorB(0.68f),
    frameR(0.24f), frameG(0.34f), frameB(0.46f),
    quadric(nullptr)
{
}

Door::Door(float px, float py, float pz, int doorStyle, float w, float h, float t)
    : style(doorStyle), width(w), height(h), thickness(t),
    isOpen(false), openAngle(0.0f), targetAngle(0.0f), openSpeed(120.0f),
    colorR(0.32f), colorG(0.50f), colorB(0.68f),
    frameR(0.24f), frameG(0.34f), frameB(0.46f),
    quadric(nullptr)
{
    SetPosition(px, py, pz);
    if (doorStyle == DOOR_DOUBLE) {
        colorR = 0.56f; colorG = 0.36f; colorB = 0.20f;
        frameR = 0.38f; frameG = 0.24f; frameB = 0.12f;
    }
}

Door::Door(const Door& other)
    : Object3D(other),
    style(other.style), width(other.width), height(other.height), thickness(other.thickness),
    isOpen(other.isOpen), openAngle(other.openAngle), targetAngle(other.targetAngle),
    openSpeed(other.openSpeed),
    colorR(other.colorR), colorG(other.colorG), colorB(other.colorB),
    frameR(other.frameR), frameG(other.frameG), frameB(other.frameB),
    quadric(nullptr)
{
}

Door& Door::operator=(const Door& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        style = other.style;
        width = other.width;
        height = other.height;
        thickness = other.thickness;
        isOpen = other.isOpen;
        openAngle = other.openAngle;
        targetAngle = other.targetAngle;
        openSpeed = other.openSpeed;
        colorR = other.colorR; colorG = other.colorG; colorB = other.colorB;
        frameR = other.frameR; frameG = other.frameG; frameB = other.frameB;
    }
    return *this;
}

Door::~Door()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Door::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Door::Init()
{
    EnsureQuadric();
    openAngle = isOpen ? 92.0f : 0.0f;
    targetAngle = openAngle;
}

void Door::SetOpen(bool open)
{
    isOpen = open;
    targetAngle = isOpen ? 92.0f : 0.0f;
}

bool Door::IsOpen() const
{
    return isOpen;
}

void Door::OnInteraction()
{
    SetOpen(!isOpen);
}

void Door::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    float diff = targetAngle - openAngle;
    float step = openSpeed * deltaTime;
    if (fabsf(diff) <= step) {
        openAngle = targetAngle;
    }
    else {
        openAngle += (diff > 0.0f ? step : -step);
    }
}

bool Door::IsBlockingPoint(float px, float pz, float playerRadius) const
{
    if (!visible || openAngle > 55.0f) return false;

    float dx = px - position[0];
    float dz = pz - position[2];
    float rad = rotation[1] * DR_PI / 180.0f;
    float c = cosf(rad);
    float s = sinf(rad);

    // تحويل النقطة لإحداثيات الباب المحلية بعد عكس الدوران حول Y
    float lx = dx * c - dz * s;
    float lz = dx * s + dz * c;

    float effHalfW = width * 0.5f * scale[0];
    float effHalfD = thickness * 0.5f * scale[2];
    return (fabsf(lx) < effHalfW + playerRadius) && (fabsf(lz) < effHalfD + playerRadius);
}

void Door::DrawFrame()
{
    float fw = 0.14f;
    float fd = thickness + 0.10f;
    float halfW = width * 0.5f;

    SetDoorMaterial(frameR, frameG, frameB, 14.0f);
    DoorBox(-halfW - fw * 0.5f, height * 0.5f, 0.0f, fw, height + fw, fd);
    DoorBox(halfW + fw * 0.5f, height * 0.5f, 0.0f, fw, height + fw, fd);
    DoorBox(0.0f, height + fw * 0.5f, 0.0f, width + fw * 2.0f, fw, fd);
}

void Door::DrawPortholeLeaf()
{
    float halfW = width * 0.5f;
    float leafW = width - 0.04f;
    float leafH = height - 0.04f;
    float halfT = thickness * 0.5f;
    float portY = leafH * 0.64f;
    float portR = leafW * 0.22f;

    glPushMatrix();
    glTranslatef(-halfW, 0.0f, 0.0f);
    glRotatef(openAngle, 0.0f, 1.0f, 0.0f);

    // جسم الباب الرئيسي
    SetDoorMaterial(colorR, colorG, colorB, 22.0f);
    DoorBox(halfW, leafH * 0.5f + 0.02f, 0.0f, leafW, leafH, thickness);

    // شريطا تقوية معدنيان
    SetDoorMaterial(frameR, frameG, frameB, 30.0f);
    DoorBox(halfW, leafH * 0.22f, halfT + 0.015f, leafW * 0.90f, 0.10f, 0.03f);
    DoorBox(halfW, leafH * 0.88f, halfT + 0.015f, leafW * 0.90f, 0.10f, 0.03f);

    // إطار نافذة القارب الدائرية (من الأمام والخلف)
    SetDoorMaterial(0.84f, 0.66f, 0.24f, 55.0f);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(halfW, portY, side * (halfT + 0.01f));
        if (side < 0) glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        gluQuadricOrientation(quadric, GLU_OUTSIDE);
        gluCylinder(quadric, portR + 0.06f, portR + 0.06f, 0.04f, 18, 1);
        glTranslatef(0.0f, 0.0f, 0.04f);
        gluDisk(quadric, portR, portR + 0.06f, 18, 1);
        glPopMatrix();
    }

    // عجلة فتح الباب الدوّارة من الخارج
    glPushMatrix();
    glTranslatef(leafW * 0.72f, leafH * 0.42f, halfT + 0.07f);
    glRotatef(openAngle * 1.5f, 0.0f, 0.0f, 1.0f);
    gluCylinder(quadric, 0.05f, 0.05f, 0.05f, 12, 1);
    gluDisk(quadric, 0.14f, 0.19f, 16, 1);
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glRotatef((float)i * 45.0f, 0.0f, 0.0f, 1.0f);
        DoorBox(0.0f, 0.0f, 0.02f, 0.40f, 0.04f, 0.03f);
        glPopMatrix();
    }
    glPopMatrix();

    // زجاج النافذة الدائرية الشفاف (يرسم أخيراً)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat gAmb[] = { 0.25f, 0.62f, 0.78f, 0.42f };
    GLfloat gDiff[] = { 0.50f, 0.86f, 0.96f, 0.42f };
    GLfloat gSpec[] = { 0.95f, 0.98f, 1.00f, 0.80f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, gAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, gDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, gSpec);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 80);
    glColor4f(0.50f, 0.86f, 0.96f, 0.42f);

    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(halfW, portY, side * (halfT + 0.03f));
        if (side < 0) glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        gluDisk(quadric, 0.0f, portR, 18, 1);
        glPopMatrix();
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();
}

void Door::DrawDoubleLeaves()
{
    float halfW = width * 0.5f;
    float leafW = (width - 0.06f) * 0.5f;
    float leafH = height - 0.04f;
    float railW = 0.14f;
    float botH = leafH * 0.34f;
    float topH = 0.16f;
    float glassH = leafH - botH - topH;

    for (int side = -1; side <= 1; side += 2) {
        // side == -1: الدرفة اليسرى | side == 1: الدرفة اليمنى
        float hingeX = side * halfW;
        float dir = (side < 0) ? 1.0f : -1.0f;
        float cx = dir * (leafW * 0.5f);

        glPushMatrix();
        glTranslatef(hingeX, 0.0f, 0.0f);
        glRotatef(dir * openAngle, 0.0f, 1.0f, 0.0f);

        // الإطار الخشبي للدرفة (فارغ بالمنتصف للزجاج)
        SetDoorMaterial(colorR, colorG, colorB, 16.0f);
        DoorBox(cx, botH * 0.5f + 0.02f, 0.0f, leafW, botH, thickness);
        DoorBox(cx, leafH - topH * 0.5f + 0.02f, 0.0f, leafW, topH, thickness);
        DoorBox(dir * (railW * 0.5f), botH + glassH * 0.5f + 0.02f, 0.0f, railW, glassH, thickness);
        DoorBox(dir * (leafW - railW * 0.5f), botH + glassH * 0.5f + 0.02f, 0.0f, railW, glassH, thickness);

        // مقبض نحاسي عمودي من الجهتين
        SetDoorMaterial(0.86f, 0.70f, 0.28f, 64.0f);
        float handleX = dir * (leafW - railW * 0.6f);
        DoorBox(handleX, leafH * 0.48f, thickness * 0.5f + 0.06f, 0.05f, 0.42f, 0.05f);
        DoorBox(handleX, leafH * 0.48f, -thickness * 0.5f - 0.06f, 0.05f, 0.42f, 0.05f);

        // اللوح الزجاجي الشفاف في وسط الدرفة
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        GLfloat gAmb[] = { 0.26f, 0.64f, 0.78f, 0.36f };
        GLfloat gDiff[] = { 0.55f, 0.88f, 0.96f, 0.36f };
        GLfloat gSpec[] = { 0.95f, 0.98f, 1.00f, 0.80f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, gAmb);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, gDiff);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, gSpec);
        glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 80);
        glColor4f(0.55f, 0.88f, 0.96f, 0.36f);

        DoorBox(cx, botH + glassH * 0.5f + 0.02f, 0.0f, leafW - railW * 2.0f, glassH, 0.03f);

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glPopMatrix();
    }
}

void Door::Draw()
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

    DrawFrame();
    if (style == DOOR_DOUBLE) DrawDoubleLeaves();
    else                      DrawPortholeLeaf();

    glPopMatrix();
    glPopAttrib();
}