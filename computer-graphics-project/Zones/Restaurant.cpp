#include "Restaurant.h"
#include <cmath>

static const float KR_PI = 3.14159265f;

static void SetKrustyMat(float r, float g, float b, float shininess = 14.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.18f, 0.16f, 0.14f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

Restaurant::Restaurant()
    : quadric(nullptr), animTime(0.0f)
{
    // نهاية الشارع الغربي (-X) مقابل الميناء (+X)، الواجهة تدور +90 درجة لتقابل الشارع (+X)
    SetPosition(-52.0f, 0.0f, 0.0f);
    SetRotation(0.0f, 90.0f, 0.0f);
}

Restaurant::Restaurant(const Restaurant& other)
    : Object3D(other), quadric(nullptr), animTime(other.animTime)
{
}

Restaurant& Restaurant::operator=(const Restaurant& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        animTime = other.animTime;
    }
    return *this;
}

Restaurant::~Restaurant()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Restaurant::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Restaurant::Init()
{
    EnsureQuadric();
}

void Restaurant::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;
    animTime += deltaTime;
}

void Restaurant::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

void Restaurant::DrawExteriorWallsAndRoof()
{
    // الأرضية الأساسية والرصيف الأمامي (خشب دافئ)
    SetKrustyMat(0.46f, 0.30f, 0.16f, 8.0f);
    DrawBox(0.0f, 0.14f, 0.0f, 16.0f, 0.28f, 11.4f);

    // الجدار الخلفي (-Z) مصمت مع باب مطبخ داخلي
    SetKrustyMat(0.58f, 0.38f, 0.20f, 10.0f);
    DrawBox(0.0f, 2.75f, -5.2f, 15.6f, 5.1f, 0.45f);

    // أكتاف الجدار الأمامي (+Z) مع فتحة باب عريضة مفتوحة بالمنتصف
    DrawBox(-5.6f, 2.75f, 5.2f, 4.4f, 5.1f, 0.45f);
    DrawBox(5.6f, 2.75f, 5.2f, 4.4f, 5.1f, 0.45f);
    DrawBox(0.0f, 4.65f, 5.2f, 6.8f, 1.3f, 0.45f);

    // إطارات الجدران الجانبية (-X و +X) حول النوافذ الكبيرة
    for (int s = -1; s <= 1; s += 2) {
        float wx = s * 7.6f;
        DrawBox(wx, 0.90f, 0.0f, 0.45f, 1.30f, 10.6f); // الجزء السفلي
        DrawBox(wx, 4.65f, 0.0f, 0.45f, 1.30f, 10.6f); // الجزء العلوي
        DrawBox(wx, 2.75f, -4.4f, 0.45f, 2.60f, 1.8f); // عمود خلفي
        DrawBox(wx, 2.75f, 4.4f, 0.45f, 2.60f, 1.8f); // عمود أمامي
    }

    // السقف المقوّس الشهير (نصف أسطوانة خشبية ممتدة على محور X)
    SetKrustyMat(0.66f, 0.44f, 0.22f, 12.0f);
    const int segs = 14;
    const float rad = 5.65f;
    for (int i = 0; i < segs; i++) {
        float a0 = KR_PI * ((float)i / segs);
        float a1 = KR_PI * ((float)(i + 1) / segs);
        float y0 = 5.20f + sinf(a0) * rad * 0.72f;
        float z0 = cosf(a0) * rad;
        float y1 = 5.20f + sinf(a1) * rad * 0.72f;
        float z1 = cosf(a1) * rad;

        glBegin(GL_QUADS);
        glNormal3f(0.0f, sinf((a0 + a1) * 0.5f), cosf((a0 + a1) * 0.5f));
        glVertex3f(-8.0f, y0, z0);
        glVertex3f(8.0f, y0, z0);
        glVertex3f(8.0f, y1, z1);
        glVertex3f(-8.0f, y1, z1);
        glEnd();
    }

    // أضلاع خشبية بارزة فوق السقف المقوّس لإعطاء مظهر القفص الخشبي
    SetKrustyMat(0.40f, 0.24f, 0.12f, 10.0f);
    for (int r = -1; r <= 1; r++) {
        float rx = r * 7.8f;
        for (int i = 0; i <= 10; i++) {
            float a = KR_PI * ((float)i / 10.0f);
            DrawBox(rx, 5.22f + sinf(a) * rad * 0.73f, cosf(a) * rad * 1.01f, 0.38f, 0.38f, 0.38f);
        }
    }

    // المدخنة المعدنية الرفيعة أعلى السقف
    SetKrustyMat(0.32f, 0.36f, 0.42f, 40.0f);
    glPushMatrix();
    glTranslatef(3.2f, 8.2f, -1.8f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.34f, 0.28f, 2.8f, 12, 1);
    glTranslatef(0.0f, 0.0f, 2.8f);
    gluDisk(quadric, 0.0f, 0.48f, 12, 1);
    glPopMatrix();
}

void Restaurant::DrawFrontSignAndFlags()
{
    // لافتة المحار/السلطعون الحمراء المضيئة أعلى الواجهة الأمامية
    GLfloat sDiff[] = { 0.94f, 0.28f, 0.24f, 1.0f };
    GLfloat sEmit[] = { 0.36f, 0.08f, 0.06f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, sDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, sEmit);
    glColor3f(0.94f, 0.28f, 0.24f);
    DrawBox(0.0f, 6.25f, 5.45f, 5.2f, 1.4f, 0.28f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);

    // حبل الأعلام البحرية الملوّنة على طول الواجهة
    float flagColors[5][3] = {
        { 0.92f, 0.20f, 0.18f },
        { 0.96f, 0.80f, 0.16f },
        { 0.18f, 0.48f, 0.88f },
        { 0.96f, 0.96f, 0.96f },
        { 0.92f, 0.36f, 0.18f }
    };
    for (int i = 0; i < 5; i++) {
        float fx = -4.8f + i * 2.4f;
        SetKrustyMat(flagColors[i][0], flagColors[i][1], flagColors[i][2], 12.0f);
        DrawBox(fx, 4.45f, 5.52f, 0.85f, 0.95f, 0.06f);
    }
}

void Restaurant::DrawWindowsAndDoors()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat gAmb[] = { 0.25f, 0.56f, 0.68f, 0.34f };
    GLfloat gDiff[] = { 0.45f, 0.82f, 0.94f, 0.34f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, gAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, gDiff);
    glColor4f(0.45f, 0.82f, 0.94f, 0.34f);

    // زجاج النوافذ الجانبية الكبيرة (شفاف لتظهر التفاصيل الداخلية من الخارج)
    for (int s = -1; s <= 1; s += 2) {
        DrawBox(s * 7.6f, 2.75f, 0.0f, 0.12f, 2.6f, 7.0f);
    }

    // الأبواب المزدوجة في الواجهة مفتوحة جزئياً للدخول بالكاميرا
    glPushMatrix();
    glTranslatef(-1.7f, 0.28f, 5.2f);
    glRotatef(65.0f, 0.0f, 1.0f, 0.0f);
    DrawBox(0.85f, 1.85f, 0.0f, 1.65f, 3.65f, 0.12f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.7f, 0.28f, 5.2f);
    glRotatef(-65.0f, 0.0f, 1.0f, 0.0f);
    DrawBox(-0.85f, 1.85f, 0.0f, 1.65f, 3.65f, 0.12f);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Restaurant::DrawInterior()
{
    // 1. كاونتر الطلبات على شكل قارب خشبي (Cashier Boat) بالجهة اليسرى/الخلفية
    glPushMatrix();
    glTranslatef(-3.6f, 0.28f, -1.8f);
    SetKrustyMat(0.48f, 0.28f, 0.14f, 12.0f);
    DrawBox(0.0f, 0.65f, 0.0f, 4.6f, 1.3f, 2.0f);
    // مقدمة القارب
    glPushMatrix();
    glTranslatef(2.3f, 0.65f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    gluCylinder(quadric, 1.0f, 0.12f, 1.4f, 10, 1);
    glPopMatrix();
    // صندوق النقود (Cash Register) فوق القارب
    SetKrustyMat(0.76f, 0.68f, 0.24f, 38.0f);
    DrawBox(-0.6f, 1.55f, 0.1f, 0.95f, 0.55f, 0.85f);
    glPopMatrix();

    // 2. باب المطبخ الخلفي مع نافذة التقديم
    SetKrustyMat(0.38f, 0.24f, 0.12f, 10.0f);
    DrawBox(3.6f, 1.95f, -4.95f, 2.2f, 3.3f, 0.16f);
    SetKrustyMat(0.78f, 0.84f, 0.88f, 32.0f);
    DrawBox(3.6f, 2.55f, -4.85f, 1.2f, 0.75f, 0.06f);

    // 3. طاولات وكراسي دائرية (براميل خشبية) داخل صالة المطعم
    DrawTableAndStools(-3.8f, 0.28f, 2.2f, false, 0.0f, 0.0f, 0.0f);
    DrawTableAndStools(0.0f, 0.28f, 1.2f, false, 0.0f, 0.0f, 0.0f);
    DrawTableAndStools(3.8f, 0.28f, 2.2f, false, 0.0f, 0.0f, 0.0f);
    DrawTableAndStools(3.6f, 0.28f, -1.8f, false, 0.0f, 0.0f, 0.0f);

    // 4. مصباح معلّق دافئ في منتصف السقف الداخلي
    SetKrustyMat(0.28f, 0.30f, 0.34f, 32.0f);
    DrawBox(0.0f, 7.6f, 0.0f, 0.10f, 2.6f, 0.10f);
    GLfloat lDiff[] = { 1.00f, 0.90f, 0.62f, 1.0f };
    GLfloat lEmit[] = { 0.85f, 0.72f, 0.42f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, lDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, lEmit);
    glColor3f(1.00f, 0.90f, 0.62f);
    glPushMatrix();
    glTranslatef(0.0f, 6.2f, 0.0f);
    gluSphere(quadric, 0.46f, 14, 10);
    glPopMatrix();
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
}

void Restaurant::DrawTableAndStools(float cx, float cy, float cz,
    bool withUmbrella, float uR, float uG, float uB)
{
    glPushMatrix();
    glTranslatef(cx, cy, cz);

    // قاعدة وطاولة خشبية دائرية
    SetKrustyMat(0.46f, 0.28f, 0.14f, 10.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.28f, 0.22f, 1.05f, 10, 1);
    glTranslatef(0.0f, 0.0f, 1.05f);
    gluDisk(quadric, 0.0f, 1.08f, 14, 1);
    glPopMatrix();

    // كرسيان (برميلان خشبيان) على جانبي الطاولة
    SetKrustyMat(0.60f, 0.38f, 0.20f, 10.0f);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(side * 1.45f, 0.0f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, 0.34f, 0.34f, 0.68f, 10, 1);
        glTranslatef(0.0f, 0.0f, 0.68f);
        gluDisk(quadric, 0.0f, 0.34f, 10, 1);
        glPopMatrix();
    }

    // مظلة شاطئية للطاولات الخارجية
    if (withUmbrella) {
        SetKrustyMat(0.86f, 0.86f, 0.88f, 24.0f);
        glPushMatrix();
        glTranslatef(0.0f, 1.05f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, 0.06f, 0.06f, 2.15f, 8, 1);
        glPopMatrix();

        SetKrustyMat(uR, uG, uB, 14.0f);
        glPushMatrix();
        glTranslatef(0.0f, 3.15f, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, 0.06f, 1.65f, 0.58f, 12, 1);
        glPopMatrix();
    }

    glPopMatrix();
}

void Restaurant::DrawOutdoorPatio()
{
    // طاولتان خارجيتان بمظلتين ملونتين على جانبي المدخل الأمامي كما في الصورة
    DrawTableAndStools(-5.6f, 0.0f, 8.2f, true, 0.92f, 0.28f, 0.22f);
    DrawTableAndStools(5.6f, 0.0f, 8.2f, true, 0.96f, 0.72f, 0.16f);
}

void Restaurant::Draw()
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

    // 1. العناصر المعتمة أولاً (الخارج + الداخل + الجلسات الخارجية)
    DrawExteriorWallsAndRoof();
    DrawFrontSignAndFlags();
    DrawInterior();
    DrawOutdoorPatio();

    // 2. النوافذ والأبواب الزجاجية الشفافة في النهاية
    DrawWindowsAndDoors();

    glPopMatrix();
    glPopAttrib();
}