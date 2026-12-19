#include "House.h"
#include <cmath>
#include <cstdio>

static const float HS_PI = 3.14159265f;

static void SetHouseMat(float r, float g, float b, float shininess = 18.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.22f, 0.22f, 0.22f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

House::House()
    : type(HOUSE_PINEAPPLE),
    frontDoor(0.0f, 0.0f, 3.60f, DOOR_PORTHOLE, 1.7f, 2.7f, 0.16f),
    quadric(nullptr), bodyTextureLoaded(false)
{
}

House::House(float px, float py, float pz, int houseType)
    : type(houseType),
    frontDoor(0.0f, 0.0f, 3.60f, DOOR_PORTHOLE, 1.7f, 2.7f, 0.16f),
    quadric(nullptr), bodyTextureLoaded(false)
{
    SetPosition(px, py, pz);

    if (type == HOUSE_MOAI) {
        frontDoor.SetPosition(0.0f, 0.0f, 2.55f);
        frontDoor.colorR = 0.46f; frontDoor.colorG = 0.30f; frontDoor.colorB = 0.18f;
        frontDoor.frameR = 0.30f; frontDoor.frameG = 0.20f; frontDoor.frameB = 0.12f;
    }
    else if (type == HOUSE_ROCK) {
        frontDoor.SetVisible(false);
    }
}

House::House(const House& other)
    : Object3D(other),
    type(other.type),
    frontDoor(other.frontDoor),
    quadric(nullptr), bodyTexture(other.bodyTexture), bodyTextureLoaded(other.bodyTextureLoaded)
{
}

House& House::operator=(const House& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        type = other.type;
        frontDoor = other.frontDoor;
        bodyTexture = other.bodyTexture;
        bodyTextureLoaded = other.bodyTextureLoaded;
    }
    return *this;
}

House::~House()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void House::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
            gluQuadricTexture(quadric, GL_TRUE);
        }
    }
}

void House::Init()
{
    EnsureQuadric();
    frontDoor.Init();

    const char* texturePath = "textures/spongbob.bmp";
    if (type == HOUSE_MOAI) texturePath = "textures/shfek.bmp";
    else if (type == HOUSE_ROCK) texturePath = "textures/bset.bmp";

    FILE* textureFile = fopen(texturePath, "rb");
    if (textureFile != nullptr) {
        fclose(textureFile);
        bodyTexture.Load((char*)texturePath);
        bodyTextureLoaded = true;
    }
}

void House::Update(float deltaTime)
{
    frontDoor.Update(deltaTime);
}

void House::OnInteraction()
{
    if (type != HOUSE_ROCK) {
        frontDoor.OnInteraction();
    }
}

float House::GetCollisionRadius() const
{
    float maxXZ = (scale[0] > scale[2]) ? scale[0] : scale[2];
    if (type == HOUSE_PINEAPPLE) return 3.9f * maxXZ;
    if (type == HOUSE_MOAI)      return 2.9f * maxXZ;
    return 4.6f * maxXZ;
}

void House::DrawBox(float cx, float cy, float cz, float sx, float sy, float sz)
{
    float hx = sx * 0.5f, hy = sy * 0.5f, hz = sz * 0.5f;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz + hz); glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + hx, cy - hy, cz + hz);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + hx, cy + hy, cz + hz); glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - hx, cy + hy, cz + hz);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx + hx, cy - hy, cz - hz); glTexCoord2f(1.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz - hz);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx - hx, cy + hy, cz - hz); glTexCoord2f(0.0f, 1.0f); glVertex3f(cx + hx, cy + hy, cz - hz);

    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx + hx, cy - hy, cz + hz); glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + hx, cy + hy, cz - hz); glTexCoord2f(0.0f, 1.0f); glVertex3f(cx + hx, cy + hy, cz + hz);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz - hz); glTexCoord2f(1.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz + hz);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx - hx, cy + hy, cz + hz); glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - hx, cy + hy, cz - hz);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy + hy, cz + hz); glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + hx, cy + hy, cz + hz);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + hx, cy + hy, cz - hz); glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - hx, cy + hy, cz - hz);

    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hx, cy - hy, cz - hz); glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + hx, cy - hy, cz - hz);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(cx + hx, cy - hy, cz + hz); glTexCoord2f(0.0f, 1.0f); glVertex3f(cx - hx, cy - hy, cz + hz);
    glEnd();
}

void House::DrawPortholeWindow(float cx, float cy, float cz, float radius, float yawDeg)
{
    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);

    // الإطار الفولاذي
    SetHouseMat(0.32f, 0.44f, 0.56f, 45.0f);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluCylinder(quadric, radius + 0.14f, radius + 0.14f, 0.20f, 18, 1);
    glTranslatef(0.0f, 0.0f, 0.20f);
    gluDisk(quadric, radius, radius + 0.14f, 18, 1);

    // زجاج مضيء خفيف
    GLfloat wDiff[] = { 0.45f, 0.85f, 0.98f, 1.0f };
    GLfloat wEmit[] = { 0.16f, 0.34f, 0.42f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, wDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, wEmit);
    glColor3f(0.45f, 0.85f, 0.98f);
    glTranslatef(0.0f, 0.0f, -0.04f);
    gluDisk(quadric, 0.0f, radius, 18, 1);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);

    glPopMatrix();
}

void House::DrawPineappleHouse()
{
    // 1. جسم الأناناس الرئيسي: قاعدة أسطوانية مستقيمة على الأرض ثم انحناء علوي ناعم
    SetHouseMat(0.95f, 0.54f, 0.10f, 14.0f);
    if (bodyTextureLoaded) {
        bodyTexture.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
    }

    // الجزء السفلي الأسطواني (من y = 0 إلى y = 4.2)
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluCylinder(quadric, 3.55f, 3.55f, 4.2f, 24, 1);
    glPopMatrix();

    // الجزء العلوي المنحني فوق الأسطوانة (يبدأ من y = 4.2)
    glPushMatrix();
    glTranslatef(0.0f, 4.2f, 0.0f);
    glScalef(3.55f, 4.5f, 3.55f);
    gluSphere(quadric, 1.0f, 24, 16);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    // 2. لا توجد حلقات بارزة؛ قشرة الأناناس تبقى ناعمة والخامة تعطي التفاصيل.

    // 3. الأوراق الخضراء في قمة الأناناس
    SetHouseMat(0.18f, 0.72f, 0.24f, 16.0f);
    const int leaves = 8;
    for (int i = 0; i < leaves; i++) {
        float yaw = (360.0f / leaves) * i;
        glPushMatrix();
        glTranslatef(0.0f, 8.3f, 0.0f);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);
        glRotatef(28.0f + (i % 2) * 14.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric, 0.55f, 0.04f, 2.8f + (i % 2) * 0.6f, 8, 1);
        glPopMatrix();
    }

    // ورقة عمودية وسطى في القمة
    glPushMatrix();
    glTranslatef(0.0f, 8.4f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.50f, 0.04f, 3.6f, 8, 1);
    glPopMatrix();

    // 4. المدخنة الجانبية المعدنية
    SetHouseMat(0.56f, 0.64f, 0.72f, 35.0f);
    glPushMatrix();
    glTranslatef(2.6f, 6.2f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    gluCylinder(quadric, 0.34f, 0.34f, 1.3f, 12, 1);
    glTranslatef(0.0f, 0.0f, 1.3f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.34f, 0.34f, 2.0f, 12, 1);
    glPopMatrix();

    // 5. النوافذ الدائرية (يسار، يمين، وطابق علوي)
    DrawPortholeWindow(-1.85f, 4.4f, 2.95f, 0.62f, -32.0f);
    DrawPortholeWindow(1.85f, 5.4f, 2.75f, 0.62f, 32.0f);

    // 6. الباب البحري في الواجهة (+Z)
    frontDoor.Draw();
}

void House::DrawMoaiHouse()
{
    // 1. الرأس الحجري الطويل لبيت شفيق (ارتفاع 10.0)
    SetHouseMat(0.32f, 0.44f, 0.56f, 12.0f);
    if (bodyTextureLoaded) {
        bodyTexture.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glPushMatrix();
    glTranslatef(0.0f, 5.0f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, -5.0f);
    gluCylinder(quadric, 2.65f, 2.15f, 10.0f, 18, 1);
    glTranslatef(0.0f, 0.0f, 10.0f);
    gluDisk(quadric, 0.0f, 2.15f, 18, 1);
    glPopMatrix();
    // 2. الحاجب العريض البارز، مع إبقاء خامة الحجر مفعّلة.
    SetHouseMat(0.28f, 0.39f, 0.50f, 10.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    DrawBox(0.0f, 6.85f, 2.25f, 3.30f, 0.72f, 0.90f);

    // 3. الأنف الطويل البارز
    SetHouseMat(0.30f, 0.42f, 0.54f, 12.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    DrawBox(0.0f, 4.65f, 2.90f, 1.05f, 3.70f, 1.35f);

    // 4. الأذنان على الجانبين
    SetHouseMat(0.27f, 0.38f, 0.49f, 10.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    DrawBox(-2.55f, 5.0f, -0.10f, 0.65f, 3.60f, 1.40f);
    DrawBox(2.55f, 5.0f, -0.10f, 0.65f, 3.60f, 1.40f);

    glDisable(GL_TEXTURE_2D);

    // 5. عينا التمثال (نافذتان دائريتان)
    DrawPortholeWindow(-1.15f, 5.90f, 2.22f, 0.55f, -15.0f);
    DrawPortholeWindow(1.15f, 5.90f, 2.22f, 0.55f, 15.0f);

    // 6. الباب الخشبي في مكان الفم
    frontDoor.Draw();
}

void House::DrawRockHouse()
{
    // 1. القبة الصخرية البنية لبيت بسيط (ارتفاع ~4.4، أقل من نصف بيت شفيق بقليل)
    SetHouseMat(0.34f, 0.19f, 0.12f, 8.0f);
    if (bodyTextureLoaded) {
        bodyTexture.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glPushMatrix();
    glScalef(4.5f, 4.4f, 4.5f);
    gluSphere(quadric, 1.0f, 22, 16);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    // 2. دوّارة الرياح/الهوائي فوق قمة الصخرة
    SetHouseMat(0.82f, 0.64f, 0.18f, 35.0f);
    glPushMatrix();
    glTranslatef(0.0f, 4.30f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.14f, 0.10f, 1.70f, 10, 1);
    glPopMatrix();

    DrawBox(0.0f, 5.95f, 0.0f, 1.95f, 0.14f, 0.14f);
    DrawBox(0.0f, 5.95f, 0.0f, 0.14f, 0.14f, 1.95f);
}

void House::Draw()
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

    if (type == HOUSE_MOAI)      DrawMoaiHouse();
    else if (type == HOUSE_ROCK) DrawRockHouse();
    else                         DrawPineappleHouse();

    glPopMatrix();
    glPopAttrib();
}
