#include "RocketPlatform.h"
#include <cmath>

static void SetRocketMat(float r, float g, float b, float shininess = 24.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.35f, 0.35f, 0.35f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

RocketPlatform::RocketPlatform()
    : quadric(nullptr),
    animTime(0.0f),
    launched(false),
    rocketY(1.2f),
    rocketVelocity(0.0f)
{
// إرجاع المنصة نحو الزاوية الخلفية (الشمال الغربي) بعيداً عن الصخرة والمرجان
    SetPosition(-38.0f, 0.0f, -38.0f);
}

RocketPlatform::RocketPlatform(const RocketPlatform& other)
    : Object3D(other),
    quadric(nullptr),
    animTime(other.animTime),
    launched(other.launched),
    rocketY(other.rocketY),
    rocketVelocity(other.rocketVelocity)
{
}

RocketPlatform& RocketPlatform::operator=(const RocketPlatform& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        animTime = other.animTime;
        launched = other.launched;
        rocketY = other.rocketY;
        rocketVelocity = other.rocketVelocity;
    }
    return *this;
}

RocketPlatform::~RocketPlatform()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void RocketPlatform::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void RocketPlatform::Init()
{
    EnsureQuadric();
}

void RocketPlatform::Launch()
{
    if (!launched) {
        launched = true;
        rocketVelocity = 2.0f;
    }
}

void RocketPlatform::ResetRocket()
{
    launched = false;
    rocketY = 1.2f;
    rocketVelocity = 0.0f;
}

bool RocketPlatform::IsLaunched() const
{
    return launched;
}

void RocketPlatform::Update(float deltaTime)
{
    if (deltaTime <= 0.0f) return;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    animTime += deltaTime;

    if (launched) {
        rocketVelocity += 9.5f * deltaTime; // تسارع الإقلاع
        rocketY += rocketVelocity * deltaTime;
        if (rocketY > 95.0f) {
            rocketY = 95.0f;
            rocketVelocity = 0.0f;
        }
    }
}

void RocketPlatform::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

void RocketPlatform::DrawLaunchPad()
{
    // القاعدة الخرسانية العريضة
    SetRocketMat(0.46f, 0.48f, 0.52f, 10.0f);
    DrawBox(0.0f, 0.35f, 0.0f, 12.0f, 0.70f, 12.0f);

    // منصة الإقلاع الدائرية المعدنية بالمنتصف
    SetRocketMat(0.30f, 0.32f, 0.36f, 28.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.72f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 3.6f, 3.2f, 0.45f, 18, 1);
    glTranslatef(0.0f, 0.0f, 0.45f);
    gluDisk(quadric, 0.0f, 3.2f, 18, 1);
    glPopMatrix();

    // 4 أعمدة أمان على الزوايا مع إضاءة تحذيرية حمراء وامضة
    float pulse = 0.5f + 0.5f * sinf(animTime * 4.5f);
    GLfloat warnEmit[] = { 0.85f * pulse, 0.16f * pulse, 0.10f * pulse, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            SetRocketMat(0.92f, 0.72f, 0.16f, 16.0f);
            DrawBox(sx * 5.4f, 1.15f, sz * 5.4f, 0.35f, 1.4f, 0.35f);

            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, warnEmit);
            glColor3f(0.98f, 0.24f, 0.16f);
            glPushMatrix();
            glTranslatef(sx * 5.4f, 1.98f, sz * 5.4f);
            gluSphere(quadric, 0.22f, 10, 8);
            glPopMatrix();
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
        }
    }
}

void RocketPlatform::DrawGantryTower()
{
    // برج الإطلاق المعدني الجانبي (على يسار الصاروخ)
    SetRocketMat(0.76f, 0.24f, 0.20f, 20.0f);
    DrawBox(-4.2f, 5.2f, 0.0f, 0.45f, 9.8f, 0.45f);
    DrawBox(-4.2f, 5.2f, -1.6f, 0.45f, 9.8f, 0.45f);
    DrawBox(-2.8f, 5.2f, 0.0f, 0.45f, 9.8f, 0.45f);
    DrawBox(-2.8f, 5.2f, -1.6f, 0.45f, 9.8f, 0.45f);

    // عوارض أفقية للبرج
    for (int i = 0; i < 4; i++) {
        float y = 2.0f + i * 2.4f;
        DrawBox(-3.5f, y, -0.8f, 1.6f, 0.25f, 1.8f);
    }

    // ذراعان معدنيتان تمتدان نحو جسم الصاروخ
    SetRocketMat(0.32f, 0.36f, 0.42f, 32.0f);
    DrawBox(-1.9f, 4.4f, -0.4f, 1.8f, 0.26f, 0.30f);
    DrawBox(-1.9f, 7.2f, -0.4f, 1.8f, 0.26f, 0.30f);
}

void RocketPlatform::DrawRocket()
{
    glPushMatrix();
    float shakeX = (launched && rocketY < 45.0f) ? 0.08f * sinf(animTime * 45.0f) : 0.0f;
    float shakeZ = (launched && rocketY < 45.0f) ? 0.08f * cosf(animTime * 52.0f) : 0.0f;
    glTranslatef(shakeX, rocketY, shakeZ);

    // الجسم الرئيسي الأبيض للصاروخ
    SetRocketMat(0.92f, 0.94f, 0.96f, 36.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 1.35f, 1.35f, 6.2f, 20, 1);
    glPopMatrix();

    // شريط أحمر زخرفي حول منتصف الجسم
    SetRocketMat(0.88f, 0.18f, 0.18f, 28.0f);
    glPushMatrix();
    glTranslatef(0.0f, 3.2f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 1.38f, 1.38f, 0.85f, 20, 1);
    glPopMatrix();

    // المقدمة المخروطية الحمراء (Nose Cone)
    glPushMatrix();
    glTranslatef(0.0f, 6.2f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 1.35f, 0.02f, 2.8f, 20, 1);
    glPopMatrix();

    // نافذة دائرية زرقاء في الأمام
    SetRocketMat(0.28f, 0.72f, 0.98f, 48.0f);
    glPushMatrix();
    glTranslatef(0.0f, 4.8f, 1.36f);
    gluDisk(quadric, 0.0f, 0.45f, 14, 1);
    glPopMatrix();

    // 4 زعانف حمراء في الأسفل
    SetRocketMat(0.86f, 0.20f, 0.18f, 24.0f);
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glRotatef(i * 90.0f, 0.0f, 1.0f, 0.0f);
        DrawBox(1.65f, 1.05f, 0.0f, 1.1f, 2.1f, 0.20f);
        glPopMatrix();
    }

    // فوهة المحرّك السفلية
    SetRocketMat(0.24f, 0.26f, 0.30f, 40.0f);
    glPushMatrix();
    glTranslatef(0.0f, -0.45f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.85f, 1.10f, 0.55f, 14, 1);
    glPopMatrix();

    // لهب المحرّك المتوهج عند الإقلاع
    if (launched) {
        float flicker = 0.85f + 0.30f * sinf(animTime * 36.0f);
        GLfloat fDiff[] = { 1.00f, 0.62f, 0.12f, 0.92f };
        GLfloat fEmit[] = { 0.98f, 0.48f, 0.08f, 1.0f };
        GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };

        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, fDiff);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, fEmit);
        glColor3f(1.00f, 0.62f, 0.12f);

        glPushMatrix();
        glTranslatef(0.0f, -0.45f, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, 0.78f, 0.04f, 4.2f * flicker, 14, 1);
        glPopMatrix();

        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    }

    glPopMatrix();
}

void RocketPlatform::Draw()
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

    DrawLaunchPad();
    DrawGantryTower();
    DrawRocket();

    glPopMatrix();
    glPopAttrib();
}