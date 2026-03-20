#include <GLFW/glfw3.h>
#include <iostream>  
#include <cmath>
#include <vector>
#include "erstelleFormen.h"

std::vector<dreiecke> Dreiecke;

void erstelleDreieck(float x1, float y1, float z1,
    float x2, float y2, float z2,
    float x3, float y3, float z3,
    float r, float g, float b) {
    dreiecke neu;

    neu.x1 = x1; neu.y1 = y1; neu.z1 = z1;
    neu.x2 = x2; neu.y2 = y2; neu.z2 = z2;
    neu.x3 = x3; neu.y3 = y3; neu.z3 = z3;

    neu.r = r; neu.g = g; neu.b = b;

    Dreiecke.push_back(neu);
}
void erstelleQuadrat(
    float posx, float posy,
    float höhe, float breite,
    float r, float g, float b) {


    dreiecke neu1;
    dreiecke neu2;

    neu1.x1 = posx;              neu1.y1 = posy;              neu1.z1 = 0;
    neu1.x2 = posx + breite;     neu1.y2 = posy;              neu1.z2 = 0;
    neu1.x3 = posx;              neu1.y3 = posy + höhe;       neu1.z3 = 0;

    neu2.x1 = posx + breite;     neu2.y1 = posy;              neu2.z1 = 0;
    neu2.x2 = posx + breite;     neu2.y2 = posy + höhe;       neu2.z2 = 0;
    neu2.x3 = posx;              neu2.y3 = posy + höhe;       neu2.z3 = 0;

    // Farben zuweisen
    neu1.r = r; neu1.g = g; neu1.b = b;
    neu2.r = r; neu2.g = g; neu2.b = b;

    // Zur Liste hinzufügen
    Dreiecke.push_back(neu1);
    Dreiecke.push_back(neu2);
}

std::vector<float> dreieckeZuVertices() {
    std::vector<float> vertices;

    for (const auto& d : Dreiecke) {
        // Punkt 1: x, y, z, r, g, b
        vertices.push_back(d.x1);
        vertices.push_back(d.y1);
        vertices.push_back(d.z1);
        vertices.push_back(d.r);
        vertices.push_back(d.g);
        vertices.push_back(d.b);

        // Punkt 2
        vertices.push_back(d.x2);
        vertices.push_back(d.y2);
        vertices.push_back(d.z2);
        vertices.push_back(d.r);
        vertices.push_back(d.g);
        vertices.push_back(d.b);

        // Punkt 3
        vertices.push_back(d.x3);
        vertices.push_back(d.y3);
        vertices.push_back(d.z3);
        vertices.push_back(d.r);
        vertices.push_back(d.g);
        vertices.push_back(d.b);
    }

    return vertices;
}

void erstelleKreis(float x, float y, float radius, float r, float g, float b, int anzahlSegmente) {
    if (anzahlSegmente < 3) anzahlSegmente = 3;

    for (int i = 0; i < anzahlSegmente; i++) {
        float winkel1 = (2.0f * 3.14159f * i) / anzahlSegmente;
        float winkel2 = (2.0f * 3.14159f * (i + 1)) / anzahlSegmente;

        float x1 = x + radius * cos(winkel1);
        float y1 = y + radius * sin(winkel1);

        float x2 = x + radius * cos(winkel2);
        float y2 = y + radius * sin(winkel2);

        erstelleDreieck(
            x, y, 0.0f,    // Mittelpunkt
            x1, y1, 0.0f,  // Punkt 1 auf Kreisrand
            x2, y2, 0.0f,  // Punkt 2 auf Kreisrand
            r, g, b        // Farbe
        );
    }
}