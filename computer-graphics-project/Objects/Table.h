#pragma once
#include "../Core/Object3D.h"
#include "../gltexture.h"

enum TableStyle
{
    TABLE_ROUND = 0,
    TABLE_RECT = 1,
    TABLE_COUNTER = 2
};

class Table : public Object3D
{
public:
    int style;
    float tableWidth;
    float tableDepth;
    float tableHeight;
    float colorR, colorG, colorB;
    float legR, legG, legB;

    Table();
    Table(float px, float py, float pz,
        int tableStyle = TABLE_ROUND,
        float w = 2.0f, float d = 1.4f, float h = 1.05f);
    Table(const Table& other);
    Table& operator=(const Table& other);
    ~Table() override;

    void Init() override;
    void Update(float deltaTime) override;
    void Draw() override;

    float GetTopY() const;
    float GetCollisionRadius() const;
    void GetHalfExtents(float& hx, float& hz) const;

private:
    GLUquadric* quadric;

    void EnsureQuadric();
    void DrawRoundTable();
    void DrawRectTable();
    void DrawCounter();
};