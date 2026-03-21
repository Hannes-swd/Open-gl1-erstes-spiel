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
    // Fenster erstellen
    if (!glfwInit()) return -1;
    window = glfwCreateWindow(1040, 1080, "Bild anzeigen", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    // 1. Shader mit Textur erstellen
    unsigned int shader = erstelleTexturShaderProgram();

    // 2. Formen erstellen: ein Quadrat, das das Bild aufnimmt
    Dreiecke.clear();
    erstelleQuadrat(-0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    // Quadrat besteht aus 2 Dreiecken; wir setzen Textur-Koordinaten für beide
    setzeTexturKoordsIndex(0, 0, 0, 1, 0, 0, 1);
    setzeTexturKoordsIndex(1, 1, 0, 1, 1, 0, 1);

    // 3. Textur laden
    unsigned int textur = ladeTextur("auto.jpg");

    // 4. Vertex-Daten erzeugen (5 floats pro Vertex: x,y,z, u,v)
    std::vector<float> vertices = dreieckeZuVerticesMitTextur();

    // 5. VAO/VBO einrichten
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Position-Attribut (location 0) – 3 floats
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Textur-Koordinaten (location 1) – 2 floats
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // 6. Hauptschleife – nur zeichnen
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textur);
        glUniform1i(glGetUniformLocation(shader, "ourTexture"), 0);

        // Offset 0,0 – das Bild bleibt an Ort
        glUniform1f(glGetUniformLocation(shader, "offsetX"), 0.0f);
        glUniform1f(glGetUniformLocation(shader, "offsetY"), 0.0f);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size() / 5);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Aufräumen
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shader);
    glfwTerminate();
    return 0;
}