#pragma once
#pragma once
#include <glad/glad.h>
#include <string>
#include <vector>

// Struktur für ein gerendertes Bild
struct RenderBild {
    unsigned int vao;
    unsigned int vbo;
    unsigned int textur;
    int anzahlVertices;  // Anzahl der Vertices (nicht Dreiecke!)
    float x;             // Aktuelle X-Position
    float y;             // Aktuelle Y-Position
};

// Klasse zum einfachen Rendern von Bildern
class BildRenderer {
private:
    unsigned int shaderProgram;
    std::vector<RenderBild> bilder;

public:
    BildRenderer();
    ~BildRenderer();

    // Ein Bild laden und zur Renderliste hinzufügen
    // Gibt die ID des Bildes zurück (Index in der Liste)
    int ladeBild(const std::string& dateipfad, float x, float y, float breite, float hoehe);

    // Position eines geladenen Bildes ändern
    void setzePosition(int id, float x, float y);

    // Alle Bilder zeichnen
    void zeichneAlle();

    // Ein bestimmtes Bild zeichnen (wenn man nur eines will)
    void zeichneBild(int id);

    // Aufräumen
    void loescheAlle();
};