#pragma once

class TestScene
{
public:
    void Init();
    void Draw();

private:
    void DrawFloor();
    void DrawRock(float x, float y, float z, float scale);
};
