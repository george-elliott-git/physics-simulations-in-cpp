#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>

// Ball parameters
float y = 0.5f;   // initial height
float v = 0.0f;   // initial velocity
float g = -0.98f; // gravity
float dt = 0.01f; // timestep
//
void drawBall(float yPos) {
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex2f(0.0f, yPos); // center
    int segments = 30;
    float radius = 0.05f;
    for (int i = 0; i <= segments; ++i) {
        float theta = i * 2.0f * 3.1415926f / segments;
        float x = radius * cosf(theta);
        float y = radius * sinf(theta) + yPos;
        glVertex2f(x, y);
    }
    glEnd();
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "Bouncing Ball OpenGL", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glewInit();

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, 0, 1, -1, 1); // simple 2D orthographic projection
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    while (!glfwWindowShouldClose(window)) {
        v += g * dt;
        y += v * dt;

        if (y < 0.05f) { // bounce
            y = 0.05f;
            v = -v * 0.8f;
        }

        glClear(GL_COLOR_BUFFER_BIT);

        drawBall(y);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
