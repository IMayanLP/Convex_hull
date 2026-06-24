#include "triangulation.h"
#include <iostream>
#include <cmath>
#include <queue>

Edge selectedEdge = {-1, -1};
int testedPoint = -1;
std::vector<Face> tempTriangulation = {};

bool isDelaunay(std::vector<Face>& triangulation, std::vector<int>& points) {
    for (Face &f: triangulation) {
        for (int p: points) {
            if (inCircle(f.a, f.b, f.c, p)) return false;
        }
    }

    return true;
}

bool inCircle(int a, int b, int c, int p) {
    Point& A = AllPoints[a];
    Point& B = AllPoints[b];
    Point& C = AllPoints[c];
    Point& P = AllPoints[p];

    float ax = A.x - P.x;
    float ay = A.y - P.y;

    float bx = B.x - P.x;
    float by = B.y - P.y;

    float cx = C.x - P.x;
    float cy = C.y - P.y;

    float det = (ax*ax + ay*ay) * (bx*cy - by*cx) - (bx*bx + by*by) * (ax*cy - ay*cx) + (cx*cx + cy*cy) * (ax*by - ay*bx);

    return det > 0;
}

std::vector<Face> delaunayTriangulation(std::vector<int> &points, std::vector<int> &hull) {
    std::vector<Face> triangulation = {};
    std::queue<Edge> queue = {};

    Face firstTriangle = findFirstTriangle(points, hull);
    triangulation.push_back(firstTriangle);

    queue.push({firstTriangle.a, firstTriangle.b});
    queue.push({firstTriangle.b, firstTriangle.c});
    queue.push({firstTriangle.c, firstTriangle.a});

    while (!queue.empty()) {
        Edge e = queue.front();
        queue.pop();

        if (countAdj(triangulation, e) >= 2 || edgeInHull(hull, e)) continue;

        int bestP = -1;
        float minCos = 1e10; // maximizar o angulo = minimizar o cosseno

        for (int p: points) {
            if (p == e.a || p == e.b) continue;

            Vector ab_prodV = {AllPoints[e.b].x - AllPoints[e.a].x, AllPoints[e.b].y - AllPoints[e.a].y};
            Vector ap_prodV = {AllPoints[p].x - AllPoints[e.a].x, AllPoints[p].y - AllPoints[e.a].y};

            if (prodVetorial2d(ab_prodV, ap_prodV) >= 0) continue;

            Vector ap = {AllPoints[p].x - AllPoints[e.a].x, AllPoints[p].y - AllPoints[e.a].y};
            Vector bp = {AllPoints[p].x - AllPoints[e.b].x, AllPoints[p].y - AllPoints[e.b].y};

            float n = norma(ap) * norma(bp);
            if (n < 1e-6f) continue;

            float cos = prodEscalar(ap, bp) / n;

            if (cos < minCos) {
                minCos = cos;
                bestP = p;
            }
        }

        if (bestP == -1) continue;

        Face newTriangle = {e.a, e.b, bestP};

        Vector ab = {AllPoints[e.b].x - AllPoints[e.a].x, AllPoints[e.b].y - AllPoints[e.a].y};
        Vector ap = {AllPoints[bestP].x - AllPoints[e.a].x, AllPoints[bestP].y - AllPoints[e.a].y};

        if (cw(ab, ap)) std::swap(newTriangle.b, newTriangle.c);

        bool faceExists = false;
        for (const Face &f: triangulation) {
            if (sameFace(f, newTriangle)) faceExists = true;
        }

        if (!faceExists) {
            triangulation.push_back(newTriangle);
            queue.push({e.a, bestP});
            queue.push({bestP, e.b});
        }
    }

    return triangulation;
}

Face findFirstTriangle(std::vector<int> &points, std::vector<int> &hull) {
    Face triangle;

    int a = hull[0], b = -1, c = -1;
    float minDist = 1e10;

    for (int p : points) {
        if (p == a) continue;

        Vector ap = {AllPoints[p].x - AllPoints[a].x, AllPoints[p].y - AllPoints[a].y};

        float d = norma(ap);

        if (d < minDist) {
            minDist = d;
            b = p;
        }
    }
    // std::cout << "indices a: " << a << "\t|\tb: " << b << "\t|\tc: " << c << std::endl;
    // std::cout << "posicao a: (" << AllPoints[a].x << ", " << AllPoints[a].y << ")" << std::endl;
    // std::cout << "posicao b: (" << AllPoints[b].x << ", " << AllPoints[b].y << ")" << std::endl;

    float minCos = 1e10; // maximizar o angulo = minimizar o cosseno

    for (int p: points) {
        if (p == a || p == b) continue;

        Vector pa = {AllPoints[p].x - AllPoints[a].x, AllPoints[p].y - AllPoints[a].y};
        Vector pb = {AllPoints[p].x - AllPoints[b].x, AllPoints[p].y - AllPoints[b].y};

        float div = norma(pa) * norma(pb);
        if (div == 0) continue;

        float cos = prodEscalar(pa, pb) / div;

        if (cos < minCos) {
            minCos = cos;
            c = p;
        }
    }

    Vector ab = {AllPoints[b].x - AllPoints[a].x, AllPoints[b].y - AllPoints[a].y};
    Vector ac = {AllPoints[c].x - AllPoints[a].x, AllPoints[c].y - AllPoints[a].y};

    if (cw(ab, ac)) {
        std::swap(b, c);
    }

    triangle.a = a;
    triangle.b = b;
    triangle.c = c;

    return triangle;
}

bool sameFace(Face fa, Face fb) {
    int count = 0;

    if (fa.a == fb.a || fa.a == fb.b || fa.a == fb.c) count++;
    if (fa.b == fb.a || fa.b == fb.b || fa.b == fb.c) count++;
    if (fa.c == fb.a || fa.c == fb.b || fa.c == fb.c) count++;

    return count == 3;
}

int countAdj(std::vector<Face> &triangulation, Edge e) {
    int count = 0;

    for (Face &f: triangulation) {
        if (edgeFind(f, e)) count++;
    }

    return count;
}

bool edgeInHull(std::vector<int> &hull, Edge e) {
    int n = hull.size();
    for (int i = 0; i < n; i++) {
        Edge t = {hull[i], hull[(i + 1) % n]};
        if ((e.a == t.a || e.a == t.b) && (e.b == t.a || e.b == t.b)) return true;
    }
    return false;
}




// RENDER
std::vector<Face> viewDelaunayTriangulation(std::vector<int> &points, std::vector<int> &hull) {
    std::vector<Face> triangulation = {};
    std::queue<Edge> queue = {};

    Face firstTriangle = findFirstTriangle(points, hull);
    triangulation.push_back(firstTriangle);
    tempTriangulation.push_back(firstTriangle);
    update();

    queue.push({firstTriangle.a, firstTriangle.b});
    queue.push({firstTriangle.b, firstTriangle.c});
    queue.push({firstTriangle.c, firstTriangle.a});

    while (!queue.empty()) {
        Edge e = queue.front();
        queue.pop();

        std::cout << "\nTestando aresta: (" << e.a << ", " << e.b << ")\n";

        selectedEdge = {e.a, e.b};
        update();

        if (countAdj(triangulation, e) >= 2 || edgeInHull(hull, e)) continue;

        int bestP = -1;
        float minCos = 1e10; // maximizar o angulo = minimizar o cosseno

        for (int p: points) {
            if (p == e.a || p == e.b) continue;

            std::cout << "Testando aresta para o ponto: " << AllPoints[p].id << " | ";

            Vector ab_prodV = {AllPoints[e.b].x - AllPoints[e.a].x, AllPoints[e.b].y - AllPoints[e.a].y};
            Vector ap_prodV = {AllPoints[p].x - AllPoints[e.a].x, AllPoints[p].y - AllPoints[e.a].y};

            if (prodVetorial2d(ab_prodV, ap_prodV) >= 0) {
                std::cout << "ponto na esquerda, ignore\n";
                continue;
            }

            Vector ap = {AllPoints[p].x - AllPoints[e.a].x, AllPoints[p].y - AllPoints[e.a].y};
            Vector bp = {AllPoints[p].x - AllPoints[e.b].x, AllPoints[p].y - AllPoints[e.b].y};

            float div = norma(ap) * norma(bp);
            if (div < 1e-6f) continue;

            float cos = prodEscalar(ap, bp) / div;

            std::cout << "cos = " << cos << " e minCos = " << minCos << " | ";

            if (cos < minCos) {
                std::cout << "novo minimo";
                minCos = cos;
                bestP = p;
            }
            std::cout << std::endl;
        }

        if (bestP == -1) {
            std::cout << "Nenhum ponto encontrado!";
            continue;
        }

        std::cout << "Melhor ponto: " << AllPoints[bestP].id << "\n";
        Face newTriangle = {e.a, e.b, bestP};

        Vector ab = {AllPoints[e.b].x - AllPoints[e.a].x, AllPoints[e.b].y - AllPoints[e.a].y};
        Vector ap = {AllPoints[bestP].x - AllPoints[e.a].x, AllPoints[bestP].y - AllPoints[e.a].y};

        if (cw(ab, ap)) {
            std::swap(newTriangle.b, newTriangle.c);
        }

        bool faceExists = false;
        for (const Face &f: triangulation) {
            int cnt = 0;

            if (f.a == newTriangle.a || f.a == newTriangle.b || f.a == newTriangle.c) cnt++;
            if (f.b == newTriangle.a || f.b == newTriangle.b || f.b == newTriangle.c) cnt++;
            if (f.c == newTriangle.a || f.c == newTriangle.b || f.c == newTriangle.c) cnt++;

            if (cnt == 3) {
                std::cout << "Face: (" << newTriangle.a << ", " << newTriangle.b << ", " << newTriangle.c << ") ja existe\n";
                faceExists = true;
            }
        }

        if (!faceExists) {
            triangulation.push_back(newTriangle);
            tempTriangulation.push_back(newTriangle);
            update();

            queue.push({e.a, bestP});
            queue.push({bestP, e.b});
        }
    }

    selectedEdge = {-1, -1};
    testedPoint = -1;
    update();

    return triangulation;
}

void renderTriangulation(const Object &polygon, GLFWwindow *window) {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0f, 0.0f, 0.0f);

    glBegin(GL_LINES);
    glVertex2f(SCREEN_MIN, 0);
    glVertex2f(SCREEN_MAX, 0);
    glVertex2f(0, SCREEN_MIN);
    glVertex2f(0, SCREEN_MAX);
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(4);

    glBegin(GL_POINTS);
    for (const auto &p: polygon.points) {
        glVertex2f(AllPoints[p].x, AllPoints[p].y);
    }
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    for (const auto &f: polygon.triangulation) {
        glBegin(GL_LINE_LOOP);
        glVertex2f(AllPoints[f.a].x, AllPoints[f.a].y);
        glVertex2f(AllPoints[f.b].x, AllPoints[f.b].y);
        glVertex2f(AllPoints[f.c].x, AllPoints[f.c].y);
        glEnd();
    }

    glColor3f(0.0f, 0.0f, 1.0f);
    for (const auto &f: tempTriangulation) {
        glBegin(GL_LINE_LOOP);
        glVertex2f(AllPoints[f.a].x, AllPoints[f.a].y);
        glVertex2f(AllPoints[f.b].x, AllPoints[f.b].y);
        glVertex2f(AllPoints[f.c].x, AllPoints[f.c].y);
        glEnd();
    }

    if (selectedEdge.a >= 0 && selectedEdge.b >= 0) {
        glColor3f(0.0f, 1.0f, 0.0f);
        glBegin(GL_LINES);
        glVertex2f(AllPoints[selectedEdge.a].x, AllPoints[selectedEdge.a].y);
        glVertex2f(AllPoints[selectedEdge.b].x, AllPoints[selectedEdge.b].y);
        glEnd();
    }

    if (testedPoint >= 0) {
        glColor3f(1.0f, 0.0f, 1.0f);
        glBegin(GL_POINTS);
        glVertex2f(AllPoints[testedPoint].x, AllPoints[testedPoint].y);
        glEnd();
    }

    if (selectedEdge.a >= 0 && selectedEdge.b >= 0 && testedPoint >= 0) {
        glColor3f(0.0f, 1.0f, 1.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(AllPoints[selectedEdge.a].x, AllPoints[selectedEdge.a].y);
        glVertex2f(AllPoints[selectedEdge.b].x, AllPoints[selectedEdge.b].y);
        glVertex2f(AllPoints[testedPoint].x, AllPoints[testedPoint].y);
        glEnd();
    }

    glfwSwapBuffers(window);
}
