#include <glad/glad.h> 
#include <GLFW/glfw3.h>

#include <iostream>  
#include <vector>
#include "input.h"
#include "mousePos.h"
#include "erstelleFormen.h"

GLFWwindow* window;

int main(void)
{
    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(1040, 1080, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    // GLAD initialisieren
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        return -1;
    }

    // Vertex Shader
    const char* vertexShaderSource = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "layout (location = 1) in vec3 aColor;\n"
        "out vec3 ourColor;\n"
        "uniform float offset;\n"
        "void main()\n"
        "{\n"
        "gl_Position = vec4(aPos.x + offset, aPos.y , aPos.z, 1.0);\n"
        "   ourColor = aColor;\n"
        "}\0";

    // Fragment Shader
    const char* fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "in vec3 ourColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(ourColor, 1.0);\n"
        "}\n\0";

    // Shader kompilieren
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // ===== HIER ERSTELLST DU DEINE DREIECKE =====




    // ===== DREIECKE IN VERTICES KONVERTIEREN =====
    std::vector<float> vertexDaten = dreieckeZuVertices();

    // OpenGL Buffer vorbereiten
    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Jetzt mit den echten Daten füllen!
    glBufferData(GL_ARRAY_BUFFER, vertexDaten.size() * sizeof(float),
        vertexDaten.data(), GL_STATIC_DRAW);

    // Position (Location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Farbe (Location = 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
        (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    float position = 0.0f;
    float geschwindigkeit = 0.001f;  // Schneller gemacht
    erstelleQuadrat(
        -0.5f, -0.5f,
        1.0f, 1.0f,
        1.0f, 0.0f, 1.0f
    );
    erstelleKreis(0.0f, 0.5f, 0.1f, 1.0f, 1.0f, 0.0f);
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);  // Diese Funktion kommt von GLAD!

        


        // ===== WICHTIG: Neue Vertices aus aktuellen Dreiecken =====
        vertexDaten = dreieckeZuVertices();

        // ===== WICHTIG: OpenGL Buffer aktualisieren =====
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertexDaten.size() * sizeof(float),
            vertexDaten.data(), GL_STATIC_DRAW);

        // ===== Shader und Zeichnen =====
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);

        int location = glGetUniformLocation(shaderProgram, "offset");
        glUniform1f(location, position);

        glDrawArrays(GL_TRIANGLES, 0, vertexDaten.size() / 6);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}