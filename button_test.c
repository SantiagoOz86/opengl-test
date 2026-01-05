#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUTTONS 10

typedef struct {
    float x, y, width, height;
    float r, g, b;
    char text[50];
    bool isHovered;
    bool isPressed;
    int id;
} Button;

Button buttons[MAX_BUTTONS];
int buttonCount = 0;
int clickCounter = 0;
float bgR = 0.1f, bgG = 0.1f, bgB = 0.15f;

void windowToOpenGL(GLFWwindow* window, double xpos, double ypos, float* x, float* y) {
    int width, height;
    glfwGetWindowSize(window, &width, &height);
    *x = (xpos / width) * 2.0f - 1.0f;
    *y = 1.0f - (ypos / height) * 2.0f;
}

bool isPointInButton(Button* btn, float x, float y) {
    return x >= btn->x && x <= btn->x + btn->width &&
           y >= btn->y && y <= btn->y + btn->height;
}

void drawButton(Button* btn) {
    float brightness = 1.0f;
    if (btn->isPressed) brightness = 0.7f;
    else if (btn->isHovered) brightness = 1.3f;
    
    glColor3f(btn->r * brightness, btn->g * brightness, btn->b * brightness);
    glBegin(GL_QUADS);
        glVertex2f(btn->x, btn->y);
        glVertex2f(btn->x + btn->width, btn->y);
        glVertex2f(btn->x + btn->width, btn->y + btn->height);
        glVertex2f(btn->x, btn->y + btn->height);
    glEnd();
    
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(btn->x, btn->y);
        glVertex2f(btn->x + btn->width, btn->y);
        glVertex2f(btn->x + btn->width, btn->y + btn->height);
        glVertex2f(btn->x, btn->y + btn->height);
    glEnd();
}

void addButton(float x, float y, float w, float h, 
               float r, float g, float b, const char* text, int id) {
    if (buttonCount >= MAX_BUTTONS) return;
    
    buttons[buttonCount].x = x;
    buttons[buttonCount].y = y;
    buttons[buttonCount].width = w;
    buttons[buttonCount].height = h;
    buttons[buttonCount].r = r;
    buttons[buttonCount].g = g;
    buttons[buttonCount].b = b;
    strncpy(buttons[buttonCount].text, text, 49);
    buttons[buttonCount].text[49] = '\0';
    buttons[buttonCount].isHovered = false;
    buttons[buttonCount].isPressed = false;
    buttons[buttonCount].id = id;
    buttonCount++;
}

void handleButtonClick(int buttonId) {
    clickCounter++;
    printf("Botón %d presionado (Total clics: %d)\n", buttonId, clickCounter);
    
    switch(buttonId) {
        case 1:
            bgR = 0.8f; bgG = 0.2f; bgB = 0.2f;
            printf("Fondo cambiado a ROJO\n");
            break;
        case 2:
            bgR = 0.2f; bgG = 0.8f; bgB = 0.2f;
            printf("Fondo cambiado a VERDE\n");
            break;
        case 3:
            bgR = 0.2f; bgG = 0.2f; bgB = 0.8f;
            printf("Fondo cambiado a AZUL\n");
            break;
        case 4:
            bgR = 0.1f; bgG = 0.1f; bgB = 0.15f;
            clickCounter = 0;
            printf("RESET - Contador en cero\n");
            break;
    }
}

void cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    float x, y;
    windowToOpenGL(window, xpos, ypos, &x, &y);
    
    for (int i = 0; i < buttonCount; i++) {
        buttons[i].isHovered = isPointInButton(&buttons[i], x, y);
    }
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        
        float x, y;
        windowToOpenGL(window, xpos, ypos, &x, &y);
        
        for (int i = 0; i < buttonCount; i++) {
            if (isPointInButton(&buttons[i], x, y)) {
                if (action == GLFW_PRESS) {
                    buttons[i].isPressed = true;
                } else if (action == GLFW_RELEASE) {
                    buttons[i].isPressed = false;
                    handleButtonClick(buttons[i].id);
                }
            }
        }
    }
}

void drawCounter() {
    // Dibujar rectángulo para el contador
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-0.95f, 0.85f);
        glVertex2f(-0.45f, 0.85f);
        glVertex2f(-0.45f, 0.95f);
        glVertex2f(-0.95f, 0.95f);
    glEnd();
    
    // Borde
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-0.95f, 0.85f);
        glVertex2f(-0.45f, 0.85f);
        glVertex2f(-0.45f, 0.95f);
        glVertex2f(-0.95f, 0.95f);
    glEnd();
}

int main(void) {
    GLFWwindow* window;

    if (!glfwInit()) {
        fprintf(stderr, "Error al inicializar GLFW\n");
        return -1;
    }

    window = glfwCreateWindow(800, 600, "Múltiples Botones - GLFW", NULL, NULL);
    if (!window) {
        fprintf(stderr, "Error al crear la ventana\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);

    // Crear botones
    addButton(-0.7f, 0.4f, 0.5f, 0.15f, 0.9f, 0.2f, 0.2f, "Rojo", 1);
    addButton(-0.7f, 0.15f, 0.5f, 0.15f, 0.2f, 0.9f, 0.2f, "Verde", 2);
    addButton(-0.7f, -0.1f, 0.5f, 0.15f, 0.2f, 0.2f, 0.9f, "Azul", 3);
    addButton(-0.7f, -0.35f, 0.5f, 0.15f, 0.7f, 0.7f, 0.1f, "Reset", 4);

    printf("=== Controles ===\n");
    printf("Botón ROJO: Cambia el fondo a rojo\n");
    printf("Botón VERDE: Cambia el fondo a verde\n");
    printf("Botón AZUL: Cambia el fondo a azul\n");
    printf("Botón RESET: Reinicia el contador y el fondo\n\n");

    while (!glfwWindowShouldClose(window)) {
        glClearColor(bgR, bgG, bgB, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        // Dibujar todos los botones
        for (int i = 0; i < buttonCount; i++) {
            drawButton(&buttons[i]);
        }
        
        // Dibujar contador
        drawCounter();
        
        // Dibujar rectángulo decorativo
        glColor3f(0.3f, 0.3f, 0.3f);
        glBegin(GL_QUADS);
            glVertex2f(0.2f, -0.5f);
            glVertex2f(0.8f, -0.5f);
            glVertex2f(0.8f, 0.5f);
            glVertex2f(0.2f, 0.5f);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}