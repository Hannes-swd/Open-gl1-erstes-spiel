#include <GLFW/glfw3.h>
#include <iostream>  
#include <vector>
#include "mousePos.h"

Vector2 GetMousePosition() {
    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    Vector2 mausposition = { mouseX ,mouseY };
    return mausposition;
}