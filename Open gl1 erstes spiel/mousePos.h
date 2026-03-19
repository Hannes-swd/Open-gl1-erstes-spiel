#pragma once

extern GLFWwindow* window;

struct Vector2 {
    float posx;
    float posy;
};
Vector2 GetMousePosition();