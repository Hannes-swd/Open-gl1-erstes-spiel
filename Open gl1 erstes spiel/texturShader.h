#pragma once
#include <glad/glad.h>

// Shader mit Textur-Unterstützung
unsigned int erstelleTexturShaderProgram();

// Shader ohne Textur (dein originaler)
unsigned int erstelleStandardShaderProgram();

// Hilfsfunktion zum Kompilieren eines Shaders
unsigned int kompiliereShader(GLenum typ, const char* quelle);
