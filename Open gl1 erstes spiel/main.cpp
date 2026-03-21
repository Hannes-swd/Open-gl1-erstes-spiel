#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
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

    // Shader
    unsigned int shader = erstelleTexturShaderProgram();

    // ===== 1. PARK (groß, Hintergrund) =====
    Dreiecke.clear();
    erstelleQuadrat(-1.0f, -1.0f, 2.0f, 2.0f, 1.0f, 1.0f, 1.0f);
    setzeTexturKoordsIndex(0, 0, 0, 1, 0, 0, 1);
    setzeTexturKoordsIndex(1, 1, 0, 1, 1, 0, 1);

    std::vector<float> parkVertices = dreieckeZuVerticesMitTextur();

    unsigned int parkVAO, parkVBO;
    glGenVertexArrays(1, &parkVAO);
    glGenBuffers(1, &parkVBO);

    glBindVertexArray(parkVAO);
    glBindBuffer(GL_ARRAY_BUFFER, parkVBO);
    glBufferData(GL_ARRAY_BUFFER, parkVertices.size() * sizeof(float),
        parkVertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // ===== 2. AUTO (klein, Vordergrund) =====
    Dreiecke.clear();
    erstelleQuadrat(-0.3f, -0.3f, 0.6f, 0.6f, 1.0f, 1.0f, 1.0f);
    setzeTexturKoordsIndex(0, 0, 0, 1, 0, 0, 1);
    setzeTexturKoordsIndex(1, 1, 0, 1, 1, 0, 1);

    std::vector<float> autoVertices = dreieckeZuVerticesMitTextur();

    unsigned int autoVAO, autoVBO;
    glGenVertexArrays(1, &autoVAO);
    glGenBuffers(1, &autoVBO);

    glBindVertexArray(autoVAO);
    glBindBuffer(GL_ARRAY_BUFFER, autoVBO);
    glBufferData(GL_ARRAY_BUFFER, autoVertices.size() * sizeof(float),
        autoVertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Texturen laden
    unsigned int parkBild = ladeTextur("park.png");
    unsigned int autoBild = ladeTextur("auto.jpg");

    // Hauptschleife
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);

        // 1. PARK zeichnen
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, parkBild);
        glUniform1i(glGetUniformLocation(shader, "ourTexture"), 0);
        glUniform1f(glGetUniformLocation(shader, "offsetX"), 0.0f);
        glUniform1f(glGetUniformLocation(shader, "offsetY"), 0.0f);

        glBindVertexArray(parkVAO);
        glDrawArrays(GL_TRIANGLES, 0, parkVertices.size() / 5);

        // 2. AUTO zeichnen (darüber)
        glBindTexture(GL_TEXTURE_2D, autoBild);
        glUniform1i(glGetUniformLocation(shader, "ourTexture"), 0);
        glUniform1f(glGetUniformLocation(shader, "offsetX"), 0.0f);  // Auto in der Mitte
        glUniform1f(glGetUniformLocation(shader, "offsetY"), 0.0f);

        glBindVertexArray(autoVAO);
        glDrawArrays(GL_TRIANGLES, 0, autoVertices.size() / 5);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Aufräumen
    glDeleteVertexArrays(1, &parkVAO);
    glDeleteBuffers(1, &parkVBO);
    glDeleteVertexArrays(1, &autoVAO);
    glDeleteBuffers(1, &autoVBO);
    glDeleteProgram(shader);
    glfwTerminate();
    return 0;
}