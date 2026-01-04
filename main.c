#include <GLFW/glfw3.h>
#include <stdio.h>

int main(void) {
    GLFWwindow* window;

    if (!glfwInit()) {
        fprintf(stderr, "Error inicializando GLFW\n");
        return -1;
    }

    window = glfwCreateWindow(640, 480, "OpenGL en Alpine", NULL, NULL);
    if (!window) {
        fprintf(stderr, "Error creando ventana\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        
        // Triángulo simple
        glBegin(GL_TRIANGLES);
        glColor3f(1.0f, 0.0f, 0.0f); glVertex2f(0.0f, 0.5f);
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f(-0.5f, -0.5f);
        glColor3f(0.0f, 0.0f, 1.0f); glVertex2f(0.5f, -0.5f);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}