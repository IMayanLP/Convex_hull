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

    Object polygon;
    // polygon.points = gerarPontosAleatorios(100, false);
    polygon.points = gerarPontosAleatoriosComDistMin(10, 50);
    polygon.convex_hull = convexHull(polygon.points);
    polygon.triangulation = delaunayTriangulation(polygon.points, polygon.convex_hull);
    polygon.arbitraty_triangulation = arbitraryTriangulation(polygon.points, polygon.convex_hull);

    std::cout << "Fecho Convexo: ";
    for (auto i: polygon.convex_hull) {
        std::cout << AllPoints[i].id << " ";
    }

    std::cout << "\nTriangulacao: \n";
    for (auto f: polygon.triangulation) {
        std::cout << "f [" << AllPoints[f.a].id << " " << AllPoints[f.b].id << " " << AllPoints[f.c].id << "]" << std::endl;
    }

    if (isDelaunay(polygon.triangulation, polygon.points)) {
        std::cout << "\nDelaunay valido\n";
    } else {
        std::cout << "\nTriangulacao invalida\n";
    }

    bool showConvexHull = true;
    bool showDelaunayCircles = false;
    bool onePressedLastFrame = false;
    bool twoPressedLastFrame = false;
    bool showDelaunayOrArbitrary = true;
    bool threePressedLastFrame = false;
    bool spacePressedLastFrame = false;

    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
            if (!onePressedLastFrame) {
                showDelaunayCircles = !showDelaunayCircles;
                onePressedLastFrame = true;
            }
        } else onePressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
            if (!twoPressedLastFrame) {
                showConvexHull = !showConvexHull;
                twoPressedLastFrame = true;
            }
        } else twoPressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
            if (!threePressedLastFrame) {
                showDelaunayOrArbitrary = !showDelaunayOrArbitrary;
                threePressedLastFrame = true;
            }
        } else threePressedLastFrame = false;

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            if (!spacePressedLastFrame) {
                double mouseX, mouseY;
                glfwGetCursorPos(window, &mouseX, &mouseY);
                int newPoint = gerarPonto(mouseX - 400, (mouseY - 400) * -1);

                polygon.points.push_back(newPoint);
                polygon.convex_hull = convexHull(polygon.points);
                polygon.triangulation = delaunayTriangulation(polygon.points, polygon.convex_hull);
                polygon.arbitraty_triangulation = arbitraryTriangulation(polygon.points, polygon.convex_hull);

                spacePressedLastFrame = true;
            }
        } else spacePressedLastFrame = false;

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glColor3f(1.0f, 1.0f, 1.0f);

        glBegin(GL_LINES);
        glVertex2f(SCREEN_MIN, 0);
        glVertex2f(SCREEN_MAX, 0);
        glVertex2f(0, SCREEN_MIN);
        glVertex2f(0, SCREEN_MAX);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(0.8f, 0.8f, 1.0f);
        for (const auto& p : polygon.convex_hull) {
            glVertex2f(AllPoints[p].x, AllPoints[p].y);
        }
        glEnd();

        if (showDelaunayCircles && showDelaunayOrArbitrary) {
            glColor3f(0.0f, 0.0f, 1.0f);
            for (const auto &f: polygon.triangulation) {
                Vector a = {AllPoints[f.a].x, AllPoints[f.a].y};
                Vector b = {AllPoints[f.b].x, AllPoints[f.b].y};
                Vector c = {AllPoints[f.c].x, AllPoints[f.c].y};

                drawDelaunayCircle(a, b, c, 100);
            }
        } else if (showDelaunayCircles && !showDelaunayOrArbitrary) {
            glColor3f(0.0f, 0.0f, 1.0f);
            for (const auto &f: polygon.arbitraty_triangulation) {
                Vector a = {AllPoints[f.a].x, AllPoints[f.a].y};
                Vector b = {AllPoints[f.b].x, AllPoints[f.b].y};
                Vector c = {AllPoints[f.c].x, AllPoints[f.c].y};

                drawDelaunayCircle(a, b, c, 100);
            }
        }

        if (showDelaunayOrArbitrary) {
            glColor3f(1.0f, 0.0f, 0.0f);
            for (const auto &f: polygon.triangulation) {
                glBegin(GL_LINE_LOOP);
                glVertex2f(AllPoints[f.a].x, AllPoints[f.a].y);
                glVertex2f(AllPoints[f.b].x, AllPoints[f.b].y);
                glVertex2f(AllPoints[f.c].x, AllPoints[f.c].y);
                glEnd();
            }
        } else {
            glColor3f(1.0f, 0.0f, 0.0f);
            for (const auto &f: polygon.arbitraty_triangulation) {
                glBegin(GL_LINE_LOOP);
                glVertex2f(AllPoints[f.a].x, AllPoints[f.a].y);
                glVertex2f(AllPoints[f.b].x, AllPoints[f.b].y);
                glVertex2f(AllPoints[f.c].x, AllPoints[f.c].y);
                glEnd();
            }
        }

        if (showConvexHull) {
            glColor3f(0.0f, 0.0f, 0.0f);
            glBegin(GL_LINE_LOOP);
            for(const auto& p : polygon.convex_hull) {
                glVertex2f(AllPoints[p].x, AllPoints[p].y);
            }
            glEnd();
        }

        glPointSize(4);
        glColor3f(0.6f, 0.0f, 0.0f);
        glBegin(GL_POINTS);
        for (const auto &p: polygon.points) {
            glVertex2f(AllPoints[p].x, AllPoints[p].y);
        }
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
