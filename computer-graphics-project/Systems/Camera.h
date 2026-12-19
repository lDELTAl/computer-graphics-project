#pragma once

class CollisionManager;

class Camera
{
private:
    float position[3];
    float speed;
    float yaw;
    float pitch;

public:
    Camera();
    void Init();
    void Update(const bool keys[256], float deltaTime);
    void ApplyView() const;
    void Rotate(float yawDelta, float pitchDelta);
    void SetCollisionManager(const CollisionManager* manager);

    void SetPosition(float x, float y, float z);
    const float* GetPosition() const;

private:
    const CollisionManager* collisionManager;
};


