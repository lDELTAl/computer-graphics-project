#pragma once

class Object3D
{
protected:
    float position[3];
    float rotation[3];
    float scale[3];
    bool visible;

public:
    Object3D();
    virtual ~Object3D() = default;

    virtual void Init();
    virtual void Update(float deltaTime);
    virtual void Draw();
    virtual void OnInteraction();

    void SetPosition(float x, float y, float z);
    void SetRotation(float x, float y, float z);
    void SetScale(float x, float y, float z);
    const float* GetPosition() const;
    bool IsVisible() const;
    void SetVisible(bool value);
};

