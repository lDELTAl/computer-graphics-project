#include "Table.h"
#include <cmath>

static void TableBox(float cx, float cy, float cz, float sx, float sy, float sz)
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

static void SetTableMat(float r, float g, float b, float shininess = 14.0f)
{
    GLfloat amb[] = { r * 0.42f, g * 0.42f, b * 0.42f, 1.0f };
    GLfloat diff[] = { r, g, b, 1.0f };
    GLfloat spec[] = { 0.16f, 0.15f, 0.12f, 1.0f };
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, (GLint)shininess);
    glColor3f(r, g, b);
}

Table::Table()
    : style(TABLE_ROUND), tableWidth(2.0f), tableDepth(1.4f), tableHeight(1.05f),
    colorR(0.68f), colorG(0.46f), colorB(0.24f),
    legR(0.45f), legG(0.28f), legB(0.14f),
    quadric(nullptr)
{
}

Table::Table(float px, float py, float pz, int tableStyle, float w, float d, float h)
    : style(tableStyle), tableWidth(w), tableDepth(d), tableHeight(h),
    colorR(0.68f), colorG(0.46f), colorB(0.24f),
    legR(0.45f), legG(0.28f), legB(0.14f),
    quadric(nullptr)
{
    SetPosition(px, py, pz);
}

Table::Table(const Table& other)
    : Object3D(other),
    style(other.style), tableWidth(other.tableWidth),
    tableDepth(other.tableDepth), tableHeight(other.tableHeight),
    colorR(other.colorR), colorG(other.colorG), colorB(other.colorB),
    legR(other.legR), legG(other.legG), legB(other.legB),
    quadric(nullptr)
{
}

Table& Table::operator=(const Table& other)
{
    if (this != &other) {
        Object3D::operator=(other);
        style = other.style;
        tableWidth = other.tableWidth;
        tableDepth = other.tableDepth;
        tableHeight = other.tableHeight;
        colorR = other.colorR; colorG = other.colorG; colorB = other.colorB;
        legR = other.legR; legG = other.legG; legB = other.legB;
    }
    return *this;
}

Table::~Table()
{
    if (quadric != nullptr) {
        gluDeleteQuadric(quadric);
        quadric = nullptr;
    }
}

void Table::EnsureQuadric()
{
    if (quadric == nullptr) {
        quadric = gluNewQuadric();
        if (quadric != nullptr) {
            gluQuadricNormals(quadric, GLU_SMOOTH);
        }
    }
}

void Table::Init() { EnsureQuadric(); }
void Table::Update(float) {}

float Table::GetTopY() const
{
    return position[1] + tableHeight * scale[1];
}

float Table::GetCollisionRadius() const
{
    float maxXZ = (scale[0] > scale[2]) ? scale[0] : scale[2];
    if (style == TABLE_ROUND) return tableWidth * 0.5f * maxXZ;
    return 0.5f * sqrtf(tableWidth * tableWidth + tableDepth * tableDepth) * maxXZ;
}

void Table::GetHalfExtents(float& hx, float& hz) const
{
    hx = tableWidth * 0.5f * scale[0];
    hz = ((style == TABLE_ROUND) ? tableWidth : tableDepth) * 0.5f * scale[2];
}

void Table::DrawRoundTable()
{
    float topR = tableWidth * 0.5f;
    float topThick = 0.12f;

    // السطح العلوي الدائري
    SetTableMat(colorR, colorG, colorB, 22.0f);
    glPushMatrix();
    glTranslatef(0.0f, tableHeight - topThick, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluCylinder(quadric, topR, topR, topThick, 22, 1);
    gluQuadricOrientation(quadric, GLU_INSIDE);
    gluDisk(quadric, 0.0f, topR, 22, 1);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    glTranslatef(0.0f, 0.0f, topThick);
    gluDisk(quadric, 0.0f, topR, 22, 1);
    glPopMatrix();

    // العمود الأوسط والقاعدة الدائرية
    SetTableMat(legR, legG, legB, 14.0f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, topR * 0.52f, topR * 0.44f, 0.10f, 18, 1);
    glTranslatef(0.0f, 0.0f, 0.10f);
    gluDisk(quadric, 0.0f, topR * 0.44f, 18, 1);
    gluCylinder(quadric, topR * 0.14f, topR * 0.11f, tableHeight - topThick - 0.10f, 14, 1);
    glPopMatrix();
}

void Table::DrawRectTable()
{
    float topThick = 0.11f;
    float legW = 0.11f;
    float legH = tableHeight - topThick;
    float ox = tableWidth * 0.5f - legW * 0.9f;
    float oz = tableDepth * 0.5f - legW * 0.9f;

    // السطح العلوي
    SetTableMat(colorR, colorG, colorB, 20.0f);
    TableBox(0.0f, tableHeight - topThick * 0.5f, 0.0f, tableWidth, topThick, tableDepth);

    // الإطار أسفل السطح + الأرجل الأربعة
    SetTableMat(legR, legG, legB, 12.0f);
    TableBox(0.0f, legH - 0.07f, oz, tableWidth - legW * 1.4f, 0.12f, 0.06f);
    TableBox(0.0f, legH - 0.07f, -oz, tableWidth - legW * 1.4f, 0.12f, 0.06f);
    TableBox(ox, legH - 0.07f, 0.0f, 0.06f, 0.12f, tableDepth - legW * 1.4f);
    TableBox(-ox, legH - 0.07f, 0.0f, 0.06f, 0.12f, tableDepth - legW * 1.4f);

    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            TableBox(sx * ox, legH * 0.5f, sz * oz, legW, legH, legW);
        }
    }
}

void Table::DrawCounter()
{
    float topThick = 0.14f;
    float bodyH = tableHeight - topThick;
    float bodyW = tableWidth - 0.14f;
    float bodyD = tableDepth - 0.20f;

    // جسم الكاونتر الخشبي
    SetTableMat(legR, legG, legB, 12.0f);
    TableBox(0.0f, bodyH * 0.5f, 0.0f, bodyW, bodyH, bodyD);

    // أضلاع خشبية زخرفية على الواجهة الأمامية (+Z)
    int ribs = (int)(bodyW / 0.45f);
    if (ribs < 3) ribs = 3;
    SetTableMat(legR * 0.78f, legG * 0.78f, legB * 0.78f, 10.0f);
    for (int i = 0; i < ribs; i++) {
        float t = (ribs == 1) ? 0.5f : ((float)i / (ribs - 1));
        float rx = -bodyW * 0.44f + bodyW * 0.88f * t;
        TableBox(rx, bodyH * 0.5f, bodyD * 0.5f + 0.02f, 0.06f, bodyH * 0.90f, 0.04f);
    }

    // السطح العلوي البارز
    SetTableMat(colorR, colorG, colorB, 24.0f);
    TableBox(0.0f, tableHeight - topThick * 0.5f, 0.0f, tableWidth, topThick, tableDepth);

    // مسند القدم النحاسي الأمامي
    SetTableMat(0.84f, 0.68f, 0.26f, 55.0f);
    glPushMatrix();
    glTranslatef(-bodyW * 0.46f, 0.20f, bodyD * 0.5f + 0.16f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    gluCylinder(quadric, 0.04f, 0.04f, bodyW * 0.92f, 10, 1);
    glPopMatrix();
}

void Table::Draw()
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

    if (style == TABLE_RECT)         DrawRectTable();
    else if (style == TABLE_COUNTER) DrawCounter();
    else                             DrawRoundTable();

    glPopMatrix();
    glPopAttrib();
}