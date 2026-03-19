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
    if (!glfwInit())
        return -1;

    window = glfwCreateWindow(1040, 1080, "Hello World", NULL, NULL);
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

    const char* fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "in vec3 ourColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(ourColor, 1.0);\n"
        "}\n\0";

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

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertexDaten.size() * sizeof(float),
        vertexDaten.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
        (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    float position = 0.0f;

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        float mouseposx = (GetMousePosition().posx / windowWidth) * 2.0f - 1.0f;
        float mouseposy = (GetMousePosition().posy / windowHeight) * 2.0f - 1.0f;
        mouseposy = -mouseposy;

        if (IstTasteGedrückt(MouseLinks))
        {
            erstelleKreis(mouseposx, mouseposy, 0.1f, 1.0f, 1.0f, 0.0f);
        }
        if (IstTasteGedrückt(MouseRechts))
        {
            erstelleKreis(mouseposx, mouseposy, 0.1f, 1.0f, 0.0f, 1.0f);
        }

        vertexDaten = dreieckeZuVertices();

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertexDaten.size() * sizeof(float),
            vertexDaten.data(), GL_STATIC_DRAW);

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