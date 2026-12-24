#include "InputManager.h"

InputManager::InputManager() : keys{}, mouseX(0), mouseY(0), leftButton(false), rightButton(false) {}
void InputManager::SetKey(unsigned int key, bool pressed) { if (key < 256) keys[key] = pressed; }
bool InputManager::IsKeyDown(unsigned int key) const { return key < 256 && keys[key]; }
void InputManager::SetMousePosition(int x, int y) { mouseX = x; mouseY = y; }
void InputManager::SetMouseButtons(bool left, bool right) { leftButton = left; rightButton = right; }
int InputManager::GetMouseX() const { return mouseX; }
int InputManager::GetMouseY() const { return mouseY; }
bool InputManager::IsLeftButtonDown() const { return leftButton; }
bool InputManager::IsRightButtonDown() const { return rightButton; }