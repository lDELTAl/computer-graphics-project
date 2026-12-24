#include "JellyfishPark.h"
#include "../Systems/TextureHelpers.h"
#include <cmath>

static const float JP_PI = 3.14159265f;

static void SetParkMat(float r, float g, float b, float shininess = 14.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.16f, 0.16f, 0.16f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

JellyfishPark::JellyfishPark()
    : parkRadius(42.0f), quadric(nullptr), animTime(0.0f), grassTextureLoaded(false)
{
    // المركز في منتصف نهاية الشارع الجنوبي (+Z) لتمتد الحديقة من x = -42 إلى x = +42
    SetPosition(0.0f, 0.0f, 56.0f);
}

JellyfishPark::JellyfishPark(const JellyfishPark& other)
    : Object3D(other),
    parkRadius(other.parkRadius),
    quadric(nullptr),
    animTime(other.animTime),
    grassTextureLoaded(false),
    jellies(other.jellies),
    corals(other.corals),
    rocks(other.rocks)
{
}

JellyfishPark& JellyfishPark::operator=(const JellyfishPark& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        parkRadius = other.parkRadius;
        animTime = other.animTime;
        jellies = other.jellies;
        corals = other.corals;
        rocks = other.rocks;
    }
    return *this;
}

JellyfishPark::~JellyfishPark()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void JellyfishPark::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
            gluQuadricTexture(quadric, GL_TRUE);
        }
    }
}

void JellyfishPark::Init()
{
    EnsureQuadric();
    if (!grassTextureLoaded) {
        TextureHelpers::LoadOrBuildColor(grassTexture, "textures/098.bmp", 112, 160, 84);
        grassTextureLoaded = true;
    }
    jellies.clear();
    corals.clear();
    rocks.clear();

    // 14 قنديل بحر موزّعة على كامل عرض الحديقة (من -38 إلى +38)
    jellies.push_back(Jellyfish(-4.8f, 6.2f, -2.5f, 0.88f, 0.96f, 0.42f, 0.86f, 0.0f, 0.8f));
    jellies.push_back(Jellyfish(1.2f, 7.0f, -1.0f, 0.82f, 0.42f, 0.78f, 0.98f, 1.3f, 0.7f));
    jellies.push_back(Jellyfish(8.0f, 6.0f, 2.8f, 0.78f, 0.92f, 0.46f, 0.96f, 2.4f, 0.7f));
    jellies.push_back(Jellyfish(-1.5f, 5.4f, 4.8f, 0.74f, 0.36f, 0.88f, 0.98f, 3.5f, 0.9f));
    jellies.push_back(Jellyfish(-12.5f, 5.6f, 1.2f, 0.84f, 0.98f, 0.42f, 0.84f, 0.8f, 0.9f));
    jellies.push_back(Jellyfish(-20.8f, 6.5f, -2.8f, 0.76f, 0.38f, 0.84f, 0.98f, 1.9f, 0.8f));
    jellies.push_back(Jellyfish(-28.5f, 5.2f, 4.5f, 0.70f, 0.88f, 0.46f, 0.98f, 3.1f, 0.7f));
    jellies.push_back(Jellyfish(-35.0f, 6.8f, -1.5f, 0.66f, 0.98f, 0.54f, 0.86f, 4.6f, 0.7f));
    jellies.push_back(Jellyfish(16.0f, 5.8f, -3.5f, 0.72f, 0.98f, 0.42f, 0.78f, 2.1f, 0.8f));
    jellies.push_back(Jellyfish(24.5f, 6.4f, 3.2f, 0.80f, 0.40f, 0.90f, 0.98f, 3.7f, 0.7f));
    jellies.push_back(Jellyfish(32.0f, 5.5f, -1.8f, 0.68f, 0.96f, 0.44f, 0.88f, 5.0f, 0.8f));
    jellies.push_back(Jellyfish(36.5f, 6.9f, 4.0f, 0.64f, 0.56f, 0.86f, 0.98f, 1.2f, 0.7f));

    for (size_t i = 0; i < jellies.size(); i++) {
        jellies[i].Init();
    }

    // صخور بنفسجية/رمادية موزّعة على محيط الحديقة الواسعة
    rocks.push_back(Rock(-10.5f, 0.0f, -6.5f, 2.2f, 1.8f, ROCK_BOULDER, 0.44f, 0.46f, 0.58f, 31));
    rocks.push_back(Rock(-25.5f, 0.0f, -7.8f, 2.6f, 2.0f, ROCK_BOULDER, 0.42f, 0.44f, 0.58f, 32));
    rocks.push_back(Rock(-36.0f, 0.0f, 5.5f, 2.8f, 2.2f, ROCK_FLAT, 0.44f, 0.46f, 0.60f, 33));
    rocks.push_back(Rock(14.8f, 0.0f, -4.8f, 2.3f, 1.7f, ROCK_FLAT, 0.46f, 0.44f, 0.60f, 34));
    rocks.push_back(Rock(28.2f, 0.0f, 6.2f, 2.6f, 2.4f, ROCK_BOULDER, 0.48f, 0.44f, 0.64f, 35));
    rocks.push_back(Rock(37.5f, 0.0f, -4.5f, 2.5f, 2.1f, ROCK_BOULDER, 0.46f, 0.42f, 0.62f, 36));
    rocks.push_back(Rock(-4.5f, 0.0f, 12.2f, 2.8f, 2.6f, ROCK_BOULDER, 0.46f, 0.42f, 0.62f, 37));
    for (size_t i = 0; i < rocks.size(); i++) {
        rocks[i].Init();
    }

    // مرجان أنبوبي أصفر وبرتقالي ومرجان متفرّع على كامل الحديقة
    corals.push_back(Coral(-7.8f, 0.0f, -7.8f, 1.45f, CORAL_TUBE, 0.95f, 0.82f, 0.22f, 21));
    corals.push_back(Coral(-5.8f, 0.0f, -6.2f, 1.15f, CORAL_BRANCH, 0.96f, 0.44f, 0.72f, 22));
    corals.push_back(Coral(10.2f, 0.0f, 4.8f, 1.40f, CORAL_TUBE, 0.98f, 0.62f, 0.16f, 23));
    corals.push_back(Coral(21.8f, 0.0f, -2.5f, 1.25f, CORAL_BRANCH, 0.82f, 0.48f, 0.92f, 24));
    corals.push_back(Coral(-16.2f, 0.0f, 6.8f, 1.30f, CORAL_FAN, 0.88f, 0.36f, 0.84f, 25));
    corals.push_back(Coral(32.8f, 0.0f, 8.5f, 1.25f, CORAL_BRAIN, 0.96f, 0.56f, 0.24f, 26));
    corals.push_back(Coral(-36.0f, 2.2f, 5.5f, 1.35f, CORAL_TUBE, 0.98f, 0.78f, 0.18f, 27));
    corals.push_back(Coral(-29.5f, 0.0f, -3.5f, 1.25f, CORAL_BRANCH, 0.96f, 0.42f, 0.76f, 28));
    for (size_t i = 0; i < corals.size(); i++) {
        corals[i].Init();
    }
}

void JellyfishPark::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    animTime += deltaTime;
    for (size_t i = 0; i < jellies.size(); i++) {
        jellies[i].Update(deltaTime);
    }
}

void JellyfishPark::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

void JellyfishPark::DrawParkGround()
{
    const int slices = 48;
    const float radX = 42.0f; // طول الحديقة 84 = بطول الشارعين الموازيين لها (الشرقي والغربي)
    const float radZ = 18.0f;

    // أرضية خضراء عشبية/طحلبية فوق مستوى الرمل (y = 0.06f)
    const float grassRepeat = 0.125f;
    TextureHelpers::UseRepeat(grassTexture);
    glEnable(GL_TEXTURE_2D);
    SetParkMat(0.72f, 0.92f, 0.66f, 6.0f);
    GLint previousMatrixMode = GL_MODELVIEW;
    glGetIntegerv(GL_MATRIX_MODE, &previousMatrixMode);
    glMatrixMode(GL_TEXTURE);
    glPushMatrix();
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    TextureHelpers::Vertex(0.5f, 0.5f, 0.0f, 0.06f, 0.0f);
    for (int i = slices; i >= 0; i--) {
        float a = (2.0f * JP_PI) * ((float)i / slices);
        float x = radX * cosf(a);
        float z = radZ * sinf(a);
        TextureHelpers::Vertex(0.5f + x * grassRepeat, 0.5f + z * grassRepeat,
            x, 0.06f, z);
    }
    glEnd();

    // Repeat the lawn map around the hills at approximately the same world-space scale.
    glMatrixMode(GL_TEXTURE);
    glLoadIdentity();
    glScalef(7.5f, 2.25f, 1.0f);
    glMatrixMode(GL_MODELVIEW);

    // تلتان عشبيتان منخفضتان على الجانبين لإعطاء عمق للحديقة
    SetParkMat(0.72f, 0.92f, 0.66f, 6.0f);
    glPushMatrix();
    glTranslatef(-18.0f, -0.35f, 5.2f);
    glScalef(11.5f, 1.25f, 7.2f);
    gluSphere(quadric, 1.0f, 16, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(19.5f, -0.35f, 5.2f);
    glScalef(11.5f, 1.25f, 7.2f);
    gluSphere(quadric, 1.0f, 16, 10);
    glPopMatrix();

    glMatrixMode(GL_TEXTURE);
    glPopMatrix();
    glMatrixMode((GLenum)previousMatrixMode);
    glDisable(GL_TEXTURE_2D);
}

void JellyfishPark::DrawEntranceStairsAndSign()
{
    // الدرج أمام نهاية الممر الجنوبي مباشرة (x = 0.0f)
    SetParkMat(0.58f, 0.40f, 0.22f, 10.0f);
    for (int i = 0; i < 4; i++) {
        float zStep = -14.0f + i * 0.65f;
        float yStep = 0.14f + i * 0.06f;
        DrawBox(0.0f, yStep * 0.5f, zStep, 3.6f, yStep, 0.58f);
    }

    // اللوحة الخشبية (Jellyfish Fields) على يسار الدرج
    SetParkMat(0.46f, 0.30f, 0.16f, 10.0f);
    DrawBox(-3.6f, 1.55f, -13.0f, 0.26f, 3.1f, 0.26f);
    DrawBox(-1.9f, 1.55f, -13.0f, 0.26f, 3.1f, 0.26f);

    SetParkMat(0.84f, 0.68f, 0.42f, 12.0f);
    DrawBox(-2.75f, 2.65f, -13.0f, 2.6f, 1.35f, 0.18f);

    SetParkMat(0.28f, 0.18f, 0.08f, 6.0f);
    DrawBox(-2.75f, 2.86f, -13.11f, 1.9f, 0.14f, 0.04f);
    DrawBox(-2.75f, 2.46f, -13.11f, 1.4f, 0.12f, 0.04f);
}

void JellyfishPark::DrawCurvedBoardwalk()
{
    // 1. الممر الخشبي المتعرّج الرئيسي داخل الحديقة
    SetParkMat(0.68f, 0.48f, 0.26f, 10.0f);
    const int planks = 26;
    for (int i = 0; i < planks; i++) {
        float t = (float)i / (planks - 1);
        float pz = -11.6f + t * 21.0f;
        float px = 2.6f * sinf(t * JP_PI * 1.35f);
        float slope = 2.6f * (JP_PI * 1.35f / 21.0f) * cosf(t * JP_PI * 1.35f);
        float yawDeg = atanf(slope) * 180.0f / JP_PI;

        glPushMatrix();
        glTranslatef(px, 0.13f, pz);
        glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);
        DrawBox(0.0f, 0.0f, 0.0f, 2.85f, 0.12f, 0.62f);
        glPopMatrix();
    }

    // 2. مسار خشبي فرعي يتّجه غرباً (-X) ليلتقي بالميناء
    const int westPlanks = 28;
    for (int i = 0; i < westPlanks; i++) {
        float t = (float)i / (westPlanks - 1);
        float px = -1.5f - t * 36.0f;
        float pz = 0.0f - t * 2.5f + 1.8f * sinf(t * JP_PI);

        glPushMatrix();
        glTranslatef(px, 0.13f, pz);
        glRotatef(90.0f + 10.0f * cosf(t * JP_PI), 0.0f, 1.0f, 0.0f);
        DrawBox(0.0f, 0.0f, 0.0f, 2.6f, 0.12f, 0.62f);
        glPopMatrix();
    }

    // 3. مسار خشبي فرعي يتّجه شرقاً (+X) لاستكشاف القسم الشرقي
    const int eastPlanks = 24;
    for (int i = 0; i < eastPlanks; i++) {
        float t = (float)i / (eastPlanks - 1);
        float px = 1.5f + t * 32.0f;
        float pz = 0.5f + t * 2.0f - 1.6f * sinf(t * JP_PI);

        glPushMatrix();
        glTranslatef(px, 0.13f, pz);
        glRotatef(90.0f - 10.0f * cosf(t * JP_PI), 0.0f, 1.0f, 0.0f);
        DrawBox(0.0f, 0.0f, 0.0f, 2.6f, 0.12f, 0.62f);
        glPopMatrix();
    }
}

void JellyfishPark::DrawCoralArch()
{
    glPushMatrix();
    glTranslatef(1.2f, 0.0f, 2.6f);
    glRotatef(18.0f, 0.0f, 1.0f, 0.0f);

    SetParkMat(0.88f, 0.48f, 0.46f, 14.0f);
    const int segs = 14;
    const float archR = 4.6f;
    for (int i = 0; i <= segs; i++) {
        float a = JP_PI * ((float)i / segs);
        float ax = archR * cosf(a);
        float ay = archR * sinf(a) * 0.92f;
        float rSeg = 0.85f + 0.16f * sinf((float)i * 1.7f);

        glPushMatrix();
        glTranslatef(ax, ay, 0.0f);
        gluSphere(quadric, rSeg, 12, 10);
        glPopMatrix();

        if (i % 2 == 1) {
            SetParkMat(0.94f, 0.56f, 0.52f, 14.0f);
            glPushMatrix();
            glTranslatef(ax + 0.45f * cosf(a), ay + 0.65f * sinf(a), (i % 4 == 1) ? 0.55f : -0.55f);
            glRotatef(-90.0f + (cosf(a) * 40.0f), 1.0f, 0.0f, 0.0f);
            gluCylinder(quadric, 0.24f, 0.08f, 1.15f, 8, 1);
            glPopMatrix();
            SetParkMat(0.88f, 0.48f, 0.46f, 14.0f);
        }
    }
    glPopMatrix();
}

void JellyfishPark::DrawGiantAnemone(float cx, float cz, float scaleF)
{
    glPushMatrix();
    glTranslatef(cx, 0.06f, cz);
    glScalef(scaleF, scaleF, scaleF);

    SetParkMat(0.56f, 0.34f, 0.56f, 12.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 1.45f, 1.05f, 2.2f, 16, 1);
    glPopMatrix();

    SetParkMat(0.96f, 0.54f, 0.72f, 16.0f);
    const int arms = 14;
    for (int i = 0; i < arms; i++) {
        float a = (2.0f * JP_PI) * ((float)i / arms);
        float sway = 8.0f * sinf(animTime * 2.0f + (float)i * 0.7f);
        glPushMatrix();
        glTranslatef(0.95f * cosf(a), 2.15f, 0.95f * sinf(a));
        glRotatef(a * 180.0f / JP_PI, 0.0f, 1.0f, 0.0f);
        glRotatef(55.0f + sway, 0.0f, 0.0f, 1.0f);
        gluCylinder(quadric, 0.22f, 0.05f, 1.35f, 8, 1);
        glPopMatrix();
    }
    glPopMatrix();
}

void JellyfishPark::DrawMushroomCorals(float cx, float cz)
{
    struct Cap { float ox, oz, h, r; };
    Cap caps[3] = {
        {  0.0f,  0.0f, 2.4f, 1.75f },
        {  1.8f, -1.2f, 1.6f, 1.15f },
        { -1.4f,  1.2f, 1.3f, 0.95f }
    };

    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glTranslatef(cx + caps[i].ox, 0.06f, cz + caps[i].oz);

        SetParkMat(0.84f, 0.68f, 0.42f, 10.0f);
        glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, caps[i].r * 0.36f, caps[i].r * 0.28f, caps[i].h, 12, 1);
        glPopMatrix();

        SetParkMat(0.94f, 0.48f, 0.22f, 18.0f);
        glPushMatrix();
        glTranslatef(0.0f, caps[i].h, 0.0f);
        glScalef(caps[i].r, caps[i].r * 0.38f, caps[i].r);
        gluSphere(quadric, 1.0f, 16, 10);
        glPopMatrix();

        glPopMatrix();
    }
}

void JellyfishPark::DrawSeaweedCluster(float cx, float cz, float height, int blades)
{
    SetParkMat(0.24f, 0.64f, 0.36f, 10.0f);
    for (int i = 0; i < blades; i++) {
        float ox = ((i % 3) - 1) * 0.42f;
        float oz = ((i / 3) - 0.5f) * 0.42f;
        float h = height * (0.75f + 0.25f * sinf((float)i * 2.1f));
        float sway = 10.0f * sinf(animTime * 1.8f + cx + (float)i);

        glPushMatrix();
        glTranslatef(cx + ox, 0.06f, cz + oz);
        glRotatef(sway, 0.0f, 0.0f, 1.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, 0.14f, 0.03f, h, 6, 1);
        glPopMatrix();
    }
}

void JellyfishPark::DrawBackRockArch(float cx, float cz)
{
    glPushMatrix();
    glTranslatef(cx, 0.0f, cz);
    glRotatef(-25.0f, 0.0f, 1.0f, 0.0f);

    SetParkMat(0.50f, 0.46f, 0.68f, 10.0f);
    const int segs = 12;
    const float r = 3.8f;
    for (int i = 0; i <= segs; i++) {
        float a = JP_PI * ((float)i / segs);
        glPushMatrix();
        glTranslatef(r * cosf(a), r * sinf(a) * 0.85f, 0.0f);
        gluSphere(quadric, 1.05f, 10, 8);
        glPopMatrix();
    }
    glPopMatrix();
}

void JellyfishPark::Draw()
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

    DrawParkGround();
    DrawEntranceStairsAndSign();
    DrawCurvedBoardwalk();
    DrawCoralArch();
    DrawGiantAnemone(-6.8f, -3.2f, 1.15f);
    DrawGiantAnemone(-22.5f, 4.2f, 0.95f);
    DrawGiantAnemone(20.5f, -3.0f, 1.05f);
    DrawMushroomCorals(7.4f, 1.8f);
    DrawMushroomCorals(28.0f, 2.5f);
    DrawBackRockArch(6.8f, 9.8f);

    DrawSeaweedCluster(-9.5f, -4.5f, 3.8f, 5);
    DrawSeaweedCluster(-18.4f, 2.2f, 3.2f, 4);
    DrawSeaweedCluster(-31.5f, -5.0f, 3.4f, 5);
    DrawSeaweedCluster(9.6f, -6.2f, 3.6f, 5);
    DrawSeaweedCluster(23.0f, -8.5f, 3.0f, 4);
    DrawSeaweedCluster(34.2f, 3.5f, 3.2f, 4);

    for (size_t i = 0; i < rocks.size(); i++) {
        rocks[i].Draw();
    }
    for (size_t i = 0; i < corals.size(); i++) {
        corals[i].Draw();
    }

    for (size_t i = 0; i < jellies.size(); i++) {
        jellies[i].Draw();
    }

    glPopMatrix();
    glPopAttrib();
}
