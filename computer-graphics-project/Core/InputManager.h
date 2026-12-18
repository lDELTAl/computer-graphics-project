#pragma once

class InputManager
{
private:
    bool keys[256];
    int mouseX;
    int mouseY;
    bool leftButton;
    bool rightButton;

public:
    InputManager();
    void SetKey(unsigned int key, bool pressed);
    bool IsKeyDown(unsigned int key) const;
    void SetMousePosition(int x, int y);
    void SetMouseButtons(bool left, bool right);
    int GetMouseX() const;
    int GetMouseY() const;
    bool IsLeftButtonDown() const;
    bool IsRightButtonDown() const;
};

