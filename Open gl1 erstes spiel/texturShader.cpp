#include "texturShader.h"
#include <iostream>

unsigned int kompiliereShader(GLenum typ, const char* quelle) {
    unsigned int shader = glCreateShader(typ);
    glShaderSource(shader, 1, &quelle, NULL);
    glCompileShader(shader);

    int erfolg;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &erfolg);
    if (!erfolg) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "FEHLER: Shader-Kompilierung fehlgeschlagen\n" << infoLog << std::endl;
    }

    return shader;
}

unsigned int erstelleTexturShaderProgram() {
    // BUG FIX: Vorher hatte der Shader nur "offset" fuer die X-Achse.
    // Jetzt gibt es offsetX und offsetY fuer beide Achsen.
    const char* vertexShaderSource = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "layout (location = 1) in vec2 aTexCoord;\n"
        "out vec2 TexCoord;\n"
        "uniform float offsetX;\n"
        "uniform float offsetY;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x + offsetX, aPos.y + offsetY, aPos.z, 1.0);\n"
        "   TexCoord = aTexCoord;\n"
        "}\0";

    const char* fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "in vec2 TexCoord;\n"
        "uniform sampler2D ourTexture;\n"
        "void main()\n"
        "{\n"
        "   FragColor = texture(ourTexture, TexCoord);\n"
        "}\0";

    unsigned int vertexShader = kompiliereShader(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fragmentShader = kompiliereShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    int erfolg;
    char infoLog[512];
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &erfolg);
    if (!erfolg) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "FEHLER: Shader-Linking fehlgeschlagen\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

unsigned int erstelleStandardShaderProgram() {
    // BUG FIX: Auch hier offsetX und offsetY statt nur offset
    const char* vertexShaderSource = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "layout (location = 1) in vec3 aColor;\n"
        "out vec3 ourColor;\n"
        "uniform float offsetX;\n"
        "uniform float offsetY;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x + offsetX, aPos.y + offsetY, aPos.z, 1.0);\n"
        "   ourColor = aColor;\n"
        "}\0";

    const char* fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "in vec3 ourColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(ourColor, 1.0);\n"
        "}\n\0";

    unsigned int vertexShader = kompiliereShader(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fragmentShader = kompiliereShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}