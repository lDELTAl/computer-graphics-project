#pragma once

class Camera
{
private:
    float position[3];
    float speed;

public:
    Camera();
    void Init();
    void Update(const bool keys[256], float deltaTime);
    void ApplyView() const;

    void SetPosition(float x, float y, float z);
    const float* GetPosition() const;
};


