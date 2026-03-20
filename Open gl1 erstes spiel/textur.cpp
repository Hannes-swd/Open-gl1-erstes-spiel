#include "textur.h"
#include "erstelleFormen.h"

// Wichtig: STB_IMAGE_IMPLEMENTATION muss VOR dem Include definiert werden
// und zwar NUR in textur.cpp, nirgendwo sonst!
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>
#include <vector>
#include <string>

// Externe Deklaration der Dreiecke aus erstelleFormen.cpp
extern std::vector<dreiecke> Dreiecke;

// Speicher fuer Textur-Koordinaten pro Dreieck
struct TexturKoords {
    float u1, v1;
    float u2, v2;
    float u3, v3;
};
static std::vector<TexturKoords> texturKoords;

// Funktion zum Laden einer Textur (benoetigt stb_image.h)
unsigned int ladeTextur(const std::string& dateipfad, BildGroesse* bildGroesse) {
    unsigned int texturID;
    glGenTextures(1, &texturID);
    glBindTexture(GL_TEXTURE_2D, texturID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int breite, hoehe, kanaele;
    stbi_set_flip_vertically_on_load(true);

    // BUG FIX 1: Letzter Parameter = 4 erzwingt immer RGBA (4 Kanaele).
    // Ohne das: bei Graustufenbildern -> kanaele=1 -> GL_RED -> schwarz-weiss!
    // Mit 4: stb_image konvertiert automatisch zu RGBA, egal was die Originaldatei hat.
    unsigned char* daten = stbi_load(dateipfad.c_str(), &breite, &hoehe, &kanaele, 4);

    if (daten) {
        // BUG FIX 2: GL_UNPACK_ALIGNMENT auf 1 setzen.
        // Standard ist 4 (OpenGL erwartet Bildzeilen auf 4-Byte-Grenzen ausgerichtet).
        // Bei Bildern mit Breiten die nicht durch 4 teilbar sind -> schraege Streifen!
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // Format ist jetzt immer GL_RGBA weil wir oben mit 4 geladen haben
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, breite, hoehe, 0, GL_RGBA, GL_UNSIGNED_BYTE, daten);
        glGenerateMipmap(GL_TEXTURE_2D);

        // Bildgroesse zurueckgeben wenn gewuenscht
        if (bildGroesse != nullptr) {
            bildGroesse->breite = breite;
            bildGroesse->hoehe = hoehe;
        }

        std::cout << "Textur geladen: " << dateipfad
            << " (" << breite << "x" << hoehe
            << ", original " << kanaele << " Kanaele -> als RGBA geladen)"
            << std::endl;
    }
    else {
        std::cout << "FEHLER: Textur konnte nicht geladen werden: " << dateipfad << std::endl;
        std::cout << "stb_image Fehler: " << stbi_failure_reason() << std::endl;
    }

    stbi_image_free(daten);
    return texturID;
}

// BUG FIX NEU: Textur-Koordinaten fuer ein bestimmtes Dreieck per Index setzen.
// Vorher gab es nur setzeTexturKoordsFuerLetztesDreieck(), was nach erstelleQuadrat()
// (das 2 Dreiecke erzeugt) nur das zweite Dreieck setzte, das erste blieb falsch!
void setzeTexturKoordsIndex(int index, float u1, float v1, float u2, float v2, float u3, float v3) {
    if ((int)texturKoords.size() <= index)
        texturKoords.resize(index + 1);
    texturKoords[index] = { u1, v1, u2, v2, u3, v3 };
}

// Alte Funktion bleibt fuer Kompatibilitaet erhalten
void setzeTexturKoordsFuerLetztesDreieck(float u1, float v1, float u2, float v2, float u3, float v3) {
    if (texturKoords.size() < Dreiecke.size()) {
        texturKoords.resize(Dreiecke.size());
    }
    TexturKoords koords;
    koords.u1 = u1; koords.v1 = v1;
    koords.u2 = u2; koords.v2 = v2;
    koords.u3 = u3; koords.v3 = v3;
    texturKoords.back() = koords;
}

// Konvertiert Dreiecke + Textur-Koordinaten in Vertex-Array (5 floats pro Vertex)
std::vector<float> dreieckeZuVerticesMitTextur() {
    std::vector<float> vertices;

    for (size_t i = 0; i < Dreiecke.size(); i++) {
        const auto& d = Dreiecke[i];
        TexturKoords tex = { 0,0, 1,0, 0.5f,1 }; // Fallback-Werte

        if (i < texturKoords.size()) {
            tex = texturKoords[i];
        }

        // Vertex 1
        vertices.push_back(d.x1);
        vertices.push_back(d.y1);
        vertices.push_back(d.z1);
        vertices.push_back(tex.u1);
        vertices.push_back(tex.v1);

        // Vertex 2
        vertices.push_back(d.x2);
        vertices.push_back(d.y2);
        vertices.push_back(d.z2);
        vertices.push_back(tex.u2);
        vertices.push_back(tex.v2);

        // Vertex 3
        vertices.push_back(d.x3);
        vertices.push_back(d.y3);
        vertices.push_back(d.z3);
        vertices.push_back(tex.u3);
        vertices.push_back(tex.v3);
    }

    return vertices;
}