#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <iostream>
#include "bildRenderer.h"

GLFWwindow* window;

int main(void)
{
    // Fenster erstellen
    if (!glfwInit()) return -1;
    window = glfwCreateWindow(1040, 1080, "Bild anzeigen", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    // BildRenderer erstellen
    BildRenderer renderer;

    // GANZ EINFACH: Bilder laden mit Position und Größe!
    int parkID = renderer.ladeBild("park.png", 1.5f, -1.0f, 2.0f, 2.0f);     // Hintergrund
    int autoID = renderer.ladeBild("auto.jpg", -0.3f, -0.3f, 0.6f, 0.6f);      // Auto in der Mitte

    // Hauptschleife
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        // Einfach alle Bilder zeichnen (in der Reihenfolge, wie sie geladen wurden)
        renderer.zeichneAlle();

        // ODER einzeln zeichnen (wenn man Kontrolle über die Reihenfolge braucht):
        // renderer.zeichneBild(parkID);
        // renderer.zeichneBild(autoID);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Alles wird automatisch im Destruktor aufgeräumt!
    glfwTerminate();
    return 0;
}