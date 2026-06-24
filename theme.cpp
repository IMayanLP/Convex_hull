#include <iostream>
#include "utils/triangulation.h"

int main() {
    glfwInit();

    GLFWwindow* window = glfwCreateWindow(SCREEN_SIZE, SCREEN_SIZE, "Trabalho 2 - Triangulacao", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGL();

    glfwSwapInterval(1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(SCREEN_MIN, SCREEN_MAX, SCREEN_MIN, SCREEN_MAX, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    std::vector<Object> theme;
    theme = carregarOBJ("../assets/theme.obj");

    for (auto object: theme) {
        std::cout << object.name << std::endl;
        for (auto p : object.points) {
            std::cout << AllPoints[p].id << " ";
        }
        std::cout << std::endl;
    }

    for (auto& object : theme) {
        object.convex_hull = convexHull(object.points);
        object.triangulation = delaunayTriangulation(object.points, object.convex_hull);
    }

    exportarOBJ("../assets/output.obj", theme, false, true);

    for (auto object: theme) {
        std::cout << "\nFecho convexo do grupo: " << object.name << std::endl;
        for (auto p : object.convex_hull) {
            std::cout << AllPoints[p].id << " ";
        }

        std::cout << "\nTriangulacao do grupo: \n";
        for (auto f: object.triangulation) {
            std::cout << "f [" << AllPoints[f.a].id << " " << AllPoints[f.b].id << " " << AllPoints[f.c].id << "]" << std::endl;
        }

        if (isDelaunay(object.triangulation, object.points)) std::cout << "Delaunay valido para o grupo: "<< object.name << "\n";
        else std::cout << "Triangulacao invalida para esse grupo\n";

        std::cout << std::endl;
    }

    float angle = 0.0f;

    int showLayer = -1;
    bool upPressedLastFrame = false;
    bool downPressedLastFrame = false;

    bool showDelaunayCircles = false;
    bool onePressedLastFrame = false;

    bool showTriangulation = true;
    bool twoPressedLastFrame = false;

    bool showInternalPoints = true;
    bool threePressedLastFrame = false;

    bool showColors = false;
    bool fourPressedLastFrame = false;

    while (!glfwWindowShouldClose(window)) {
        angle += 0.5f;
        if (angle >= 360.0f) angle -= 360.0f;

        // CONTROLES

        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
            if (!onePressedLastFrame) {
                showDelaunayCircles = !showDelaunayCircles;
                onePressedLastFrame = true;
            }
        } else onePressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
            if (!twoPressedLastFrame) {
                showTriangulation = !showTriangulation;
                twoPressedLastFrame = true;
            }
        } else twoPressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
            if (!threePressedLastFrame) {
                showInternalPoints = !showInternalPoints;
                threePressedLastFrame = true;
            }
        } else threePressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) {
            if (!fourPressedLastFrame) {
                showColors = !showColors;
                fourPressedLastFrame = true;
            }
        } else fourPressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
            double mouseX, mouseY;
            glfwGetCursorPos(window, &mouseX, &mouseY);

            std::cout << "Mouse: " << mouseX - 400 << ", " << (mouseY - 400) * -1 << std::endl;
        }

        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            if (!upPressedLastFrame) {
                if (showLayer < (int)theme.size() - 1) showLayer++;
                else showLayer = -1;
                upPressedLastFrame = true;
            }
        } else upPressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            if (!downPressedLastFrame) {
                if (showLayer > -1) showLayer--;
                else showLayer = (int)theme.size() - 1;
                downPressedLastFrame = true;
            }
        } else downPressedLastFrame = false;

        // RENDER

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glColor3f(0.0f, 0.0f, 0.0f);

        glBegin(GL_LINES);
        glVertex2f(SCREEN_MIN, 0);
        glVertex2f(SCREEN_MAX, 0);
        glVertex2f(0, SCREEN_MIN);
        glVertex2f(0, SCREEN_MAX);
        glEnd();

        glPointSize(4);

        if (showLayer != -1) {
            printObject(theme[showLayer], angle, showColors, showTriangulation, showDelaunayCircles,showInternalPoints);
        } else {
            for (auto object: theme) {
                printObject(object, angle, showColors, showTriangulation, showDelaunayCircles,showInternalPoints);
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
