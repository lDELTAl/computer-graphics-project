#include "TestScene.h"

#include <windows.h>
#include <gl.h>
#include <glu.h>

void TestScene::Init()
{
}

void TestScene::Draw()
{
    DrawFloor();

    // صخرة رئيسية أمام نقطة البداية
    DrawRock(0.0f, -1.2f, -8.0f, 2.2f);

    // صخور أصغر لتجربة الاقتراب والالتفاف حولها
    DrawRock(-5.0f, -1.4f, -12.0f, 1.4f);
    DrawRock(5.0f, -1.3f, -14.0f, 1.8f);
    DrawRock(-8.0f, -1.5f, -20.0f, 2.0f);
    DrawRock(8.0f, -1.5f, -22.0f, 2.4f);
}

void TestScene::DrawFloor()
{
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.08f, 0.22f, 0.18f);

    glBegin(GL_QUADS);
        glVertex3f(-35.0f, -2.0f,  10.0f);
        glVertex3f( 35.0f, -2.0f,  10.0f);
        glVertex3f( 35.0f, -2.0f, -40.0f);
        glVertex3f(-35.0f, -2.0f, -40.0f);
    glEnd();
}

void TestScene::DrawRock(float x, float y, float z, float scale)
{
    glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(scale, scale * 0.75f, scale);
        glColor3f(0.25f, 0.30f, 0.28f);
        gluSphere(gluNewQuadric(), 1.0, 12, 8);
    glPopMatrix();
}
