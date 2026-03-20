#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <vector>

// Struktur fuer Vertices mit Textur-Koordinaten
struct VertexMitTextur {
    float x, y, z;     // Position
    float u, v;        // Textur-Koordinaten
};

// Bildgroesse in Pixeln
struct BildGroesse {
    int breite;
    int hoehe;
};

// Funktion zum Laden einer Textur aus einer Bilddatei
// bildGroesse wird optional befuellt (kann nullptr sein)
unsigned int ladeTextur(const std::string& dateipfad, BildGroesse* bildGroesse = nullptr);

// Dreiecke mit Textur-Koordinaten zu Vertex-Array konvertieren
// Jeder Vertex: x, y, z, u, v (5 floats)
std::vector<float> dreieckeZuVerticesMitTextur();

// NEU: Textur-Koordinaten fuer ein Dreieck per Index setzen.
// Wichtig bei erstelleQuadrat(): erzeugt 2 Dreiecke (Index 0 und 1),
// also diese Funktion zweimal aufrufen!
void setzeTexturKoordsIndex(int index, float u1, float v1, float u2, float v2, float u3, float v3);

// Alte Funktion: setzt Koordinaten fuer das zuletzt hinzugefuegte Dreieck
void setzeTexturKoordsFuerLetztesDreieck(float u1, float v1, float u2, float v2, float u3, float v3);