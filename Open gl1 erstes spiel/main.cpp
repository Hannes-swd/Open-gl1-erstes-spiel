#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <iostream>  
#include <vector>
#include "input.h"
#include "mousePos.h"
#include "erstelleFormen.h"
#include "textur.h"
#include "texturShader.h"

GLFWwindow* window;

int main(void)
{
    if (!glfwInit())
        return -1;

    window = glfwCreateWindow(1040, 1080, "Auto Bild anzeigen", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    int windowWidth, windowHeight;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        return -1;
    }

    // ===== SHADER ERSTELLEN =====
    // Textur-Shader fuer das Quadrat (Auto-Bild)
    unsigned int texturShader = erstelleTexturShaderProgram();
    // Farb-Shader fuer den Kreis (kein Textur-Chaos)
    unsigned int farbShader = erstelleStandardShaderProgram();

    // ===== TEXTUR LADEN =====
    BildGroesse bildGroesse = { 0, 0 };
    unsigned int textur1 = ladeTextur("auto.jpg", &bildGroesse);
    if (textur1 == 0) {
        std::cout << "FEHLER: 'auto.jpg' konnte nicht geladen werden!" << std::endl;
    }

    // ===== QUADRAT GROESSE BERECHNEN =====
    // Breite/Hoehe = 0 -> automatisch Bildgroesse verwenden
    // Bild-Pixel in NDC umrechnen: Fenster geht von -1 bis +1 (also 2 Einheiten breit/hoch)
    // NDC-Groesse = (Pixel / Fenstergroesse) * 2
    float quadratBreite, quadratHoehe;
    if (bildGroesse.breite > 0 && bildGroesse.hoehe > 0) {
        quadratBreite = (float)bildGroesse.breite / windowWidth * 2.0f;
        quadratHoehe = (float)bildGroesse.hoehe / windowHeight * 2.0f;
        std::cout << "Auto-Groesse: " << bildGroesse.breite << "x" << bildGroesse.hoehe
            << " Pixel -> NDC " << quadratBreite << "x" << quadratHoehe << std::endl;
    }
    else {
        // Fallback falls Bild nicht geladen
        quadratBreite = 1.0f;
        quadratHoehe = 1.0f;
    }

    // Quadrat zentriert bei (0,0) platzieren
    float startX = -quadratBreite / 2.0f;
    float startY = -quadratHoehe / 2.0f;

    // ===== QUADRAT MIT TEXTUR =====
    // Wir benutzen zwei separate Dreiecke-Listen:
    // eine fuer das texturierte Quadrat, eine fuer den Kreis

    // -- Quadrat --
    std::vector<dreiecke> quadratDreiecke;
    Dreiecke.clear();
    erstelleQuadrat(startX, startY, quadratHoehe, quadratBreite, 1.0f, 1.0f, 1.0f);
    quadratDreiecke = Dreiecke; // Sicherungskopie

    // BUG FIX: erstelleQuadrat erzeugt 2 Dreiecke.
    // setzeTexturKoordsIndex(0,...) und setzeTexturKoordsIndex(1,...) separat aufrufen!
    //
    // Dreieck 0: (posx,posy) (posx+w,posy) (posx,posy+h)
    //             links-unten  rechts-unten   links-oben
    //   UV:       (0,0)        (1,0)          (0,1)
    //
    // Dreieck 1: (posx+w,posy) (posx+w,posy+h) (posx,posy+h)
    //             rechts-unten  rechts-oben      links-oben
    //   UV:       (1,0)         (1,1)             (0,1)
    setzeTexturKoordsIndex(0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f);
    setzeTexturKoordsIndex(1, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);

    std::vector<float> quadratVertices = dreieckeZuVerticesMitTextur();

    // ===== VAO/VBO fuer das Quadrat (Textur-Shader: 5 floats pro Vertex) =====
    unsigned int quadratVBO, quadratVAO;
    glGenVertexArrays(1, &quadratVAO);
    glGenBuffers(1, &quadratVBO);

    glBindVertexArray(quadratVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadratVBO);
    glBufferData(GL_ARRAY_BUFFER, quadratVertices.size() * sizeof(float),
        quadratVertices.data(), GL_STATIC_DRAW); // STATIC weil sich das Quadrat nicht veraendert

    // Position: location 0, 3 floats
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Textur-Koordinaten: location 1, 2 floats
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ===== KREIS MIT FARB-SHADER =====
    // BUG FIX: Kreis separat mit Farb-Shader rendern, damit er keine Textur bekommt
    Dreiecke.clear();
    erstelleKreis(0.5f, 0.3f, 0.3f, 1.0f, 0.5f, 0.2f, 24);
    std::vector<float> kreisVertices = dreieckeZuVertices(); // 6 floats pro Vertex (x,y,z,r,g,b)

    unsigned int kreisVBO, kreisVAO;
    glGenVertexArrays(1, &kreisVAO);
    glGenBuffers(1, &kreisVBO);

    glBindVertexArray(kreisVAO);
    glBindBuffer(GL_ARRAY_BUFFER, kreisVBO);
    glBufferData(GL_ARRAY_BUFFER, kreisVertices.size() * sizeof(float),
        kreisVertices.data(), GL_STATIC_DRAW);

    // Position: location 0, 3 floats
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Farbe: location 1, 3 floats
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ===== Position-Variablen =====
    float positionX = 0.0f;
    float positionY = 0.0f;

    // ===== RENDER-LOOP =====
    while (!glfwWindowShouldClose(window))
    {
        // Bildschirm loeschen
        glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Mausposition in NDC (-1 bis +1) umrechnen
        float mouseposx = (GetMousePosition().posx / windowWidth) * 2.0f - 1.0f;
        float mouseposy = (GetMousePosition().posy / windowHeight) * 2.0f - 1.0f;
        mouseposy = -mouseposy; // Y-Achse umdrehen (OpenGL: unten = -1, oben = +1)

        // Mit linker Maustaste bewegen
        if (IstTasteGedrückt(MouseLinks)) {
            positionX = mouseposx;
            positionY = mouseposy;
        }

        // ===== QUADRAT RENDERN (Textur-Shader) =====
        glUseProgram(texturShader);

        // Textur binden
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textur1);
        glUniform1i(glGetUniformLocation(texturShader, "ourTexture"), 0);

        // BUG FIX: Shader hat jetzt offsetX UND offsetY (siehe texturShader.cpp)
        int locX = glGetUniformLocation(texturShader, "offsetX");
        int locY = glGetUniformLocation(texturShader, "offsetY");
        if (locX != -1) glUniform1f(locX, positionX);
        if (locY != -1) glUniform1f(locY, positionY);

        glBindVertexArray(quadratVAO);
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(quadratVertices.size() / 5));
        glBindVertexArray(0);

        // ===== KREIS RENDERN (Farb-Shader) =====
        glUseProgram(farbShader);

        // Kreis bewegt sich mit (optional: entfernen wenn Kreis statisch bleiben soll)
        int locXFarb = glGetUniformLocation(farbShader, "offsetX");
        int locYFarb = glGetUniformLocation(farbShader, "offsetY");
        if (locXFarb != -1) glUniform1f(locXFarb, 0.0f); // Kreis bleibt an Ort
        if (locYFarb != -1) glUniform1f(locYFarb, 0.0f);

        glBindVertexArray(kreisVAO);
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(kreisVertices.size() / 6));
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ===== AUFRAEUMEN =====
    glDeleteVertexArrays(1, &quadratVAO);
    glDeleteBuffers(1, &quadratVBO);
    glDeleteVertexArrays(1, &kreisVAO);
    glDeleteBuffers(1, &kreisVBO);
    glDeleteProgram(texturShader);
    glDeleteProgram(farbShader);
    glfwTerminate();
    return 0;
}