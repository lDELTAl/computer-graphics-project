#include "Object3D.h"

Object3D::Object3D()
    : position{0.0f, 0.0f, 0.0f},
      rotation{0.0f, 0.0f, 0.0f},
      scale{1.0f, 1.0f, 1.0f},
      visible(true)
{
}

void Object3D::Init() {}
void Object3D::Update(float) {}
void Object3D::Draw() {}
void Object3D::OnInteraction() {}

void Object3D::SetPosition(float x, float y, float z) { position[0]=x; position[1]=y; position[2]=z; }
void Object3D::SetRotation(float x, float y, float z) { rotation[0]=x; rotation[1]=y; rotation[2]=z; }
void Object3D::SetScale(float x, float y, float z) { scale[0]=x; scale[1]=y; scale[2]=z; }
const float* Object3D::GetPosition() const { return position; }
bool Object3D::IsVisible() const { return visible; }
void Object3D::SetVisible(bool value) { visible=value; }

