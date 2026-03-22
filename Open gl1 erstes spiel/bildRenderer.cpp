#include "bildRenderer.h"
#include "textur.h"
#include "texturShader.h"
#include "erstelleFormen.h"
#include <iostream>

// Externe Deklaration (brauchen wir für die Vertex-Konvertierung)
extern std::vector<dreiecke> Dreiecke;

BildRenderer::BildRenderer() {
    shaderProgram = erstelleTexturShaderProgram();
}

BildRenderer::~BildRenderer() {
    loescheAlle();
    glDeleteProgram(shaderProgram);
}

int BildRenderer::ladeBild(const std::string& dateipfad, float x, float y, float breite, float hoehe) {
    // Temporäre Dreiecke für das Bild erstellen
    Dreiecke.clear();
    erstelleQuadrat(x, y, hoehe, breite, 1.0f, 1.0f, 1.0f);

    // Textur-Koordinaten setzen (das ganze Bild auf das Quadrat)
    setzeTexturKoordsIndex(0, 0, 0, 1, 0, 0, 1);  // Erstes Dreieck
    setzeTexturKoordsIndex(1, 1, 0, 1, 1, 0, 1);  // Zweites Dreieck

    // Vertices generieren
    std::vector<float> vertices = dreieckeZuVerticesMitTextur();

    // VAO und VBO erstellen
    unsigned int vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);

    // Position-Attribut (3 floats)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Textur-Koordinaten Attribut (2 floats)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Textur laden
    unsigned int textur = ladeTextur(dateipfad);

    // Bild speichern
    RenderBild bild;
    bild.vao = vao;
    bild.vbo = vbo;
    bild.textur = textur;
    bild.anzahlVertices = vertices.size() / 5;  // Jeder Vertex hat 5 floats
    bild.x = x;
    bild.y = y;

    bilder.push_back(bild);

    std::cout << "Bild geladen: " << dateipfad << " an Position (" << x << ", " << y << ")" << std::endl;

    return bilder.size() - 1;  // Index zurückgeben
}

void BildRenderer::setzePosition(int id, float x, float y) {
    if (id < 0 || id >= (int)bilder.size()) {
        std::cout << "FEHLER: Bild-ID " << id << " existiert nicht!" << std::endl;
        return;
    }

    bilder[id].x = x;
    bilder[id].y = y;
}

void BildRenderer::zeichneAlle() {
    glUseProgram(shaderProgram);

    for (size_t i = 0; i < bilder.size(); i++) {
        zeichneBild(i);
    }
}

void BildRenderer::zeichneBild(int id) {
    if (id < 0 || id >= (int)bilder.size()) {
        std::cout << "FEHLER: Bild-ID " << id << " existiert nicht!" << std::endl;
        return;
    }

    const RenderBild& bild = bilder[id];

    // Textur binden
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, bild.textur);
    glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0);

    // Position setzen
    glUniform1f(glGetUniformLocation(shaderProgram, "offsetX"), bild.x);
    glUniform1f(glGetUniformLocation(shaderProgram, "offsetY"), bild.y);

    // Zeichnen
    glBindVertexArray(bild.vao);
    glDrawArrays(GL_TRIANGLES, 0, bild.anzahlVertices);
}

void BildRenderer::loescheAlle() {
    for (auto& bild : bilder) {
        glDeleteVertexArrays(1, &bild.vao);
        glDeleteBuffers(1, &bild.vbo);
        glDeleteTextures(1, &bild.textur);
    }
    bilder.clear();
}