#pragma once
#include <vector>

struct dreiecke {
    float x1, y1, z1;
    float x2, y2, z2;
    float x3, y3, z3;
    float r, g, b;
};

extern std::vector<dreiecke> Dreiecke;

void erstelleDreieck(float x1, float y1, float z1,
    float x2, float y2, float z2,
    float x3, float y3, float z3,
    float r, float g, float b);

void erstelleQuadrat(
    float posx, float posy,
    float höhe, float breite,
    float r, float g, float b);

std::vector<float> dreieckeZuVertices();

void erstelleKreis(float x, float y, float radius, float r, float g, float b, int anzahlSegmente = 32);