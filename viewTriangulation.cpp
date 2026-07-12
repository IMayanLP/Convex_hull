#include <iostream>
#include "utils/triangulation.h"

int main() {
    glfwInit();

    GLFWwindow* window = glfwCreateWindow(SCREEN_SIZE, SCREEN_SIZE, "Trabalho 1 - Fecho Convexo", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGL();

    glfwSwapInterval(1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(SCREEN_MIN, SCREEN_MAX, SCREEN_MIN, SCREEN_MAX, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // std::vector<Object> theme;
    // theme = carregarOBJ("../assets/cube.obj");

    Object polygon;

    update = [&]() {
        renderTriangulation(polygon, window);
        glfwPollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    };

    polygon.points = gerarPontosAleatoriosComDistMin(20, 50);
    polygon.convex_hull = convexHull(polygon.points);
    polygon.triangulation = viewDelaunayTriangulationByTheHull(polygon.points, polygon.convex_hull);

    std::cout << "Fecho Convexo: ";
    for (auto i: polygon.convex_hull) {
        std::cout << AllPoints[i].id << " ";
    }

    std::cout << "\nTriangulacao: \n";
    for (auto f: polygon.triangulation) {
        std::cout << "f [" << AllPoints[f.a].id << " " << AllPoints[f.b].id << " " << AllPoints[f.c].id << "]" << std::endl;
    }

    update();
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
