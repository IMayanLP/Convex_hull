#include "convexHull.h"
#include <iostream>
#include <unordered_set>
#include <iostream>

std::function<void()> update;
int partitionStart = -1;
int partitionEnd = -1;
int pointP = -1;
std::vector<int> tempHull = {};

// Hull 2d
std::vector<int> convexHull(std::vector<int>& points) {
    if (points.size() <= 3) return points;

    std::vector<int> hull = {};
    std::vector<int> C1 = {};
    std::vector<int> C2 = {};

    int min = points[0];
    int max = points[points.size() - 1];

    for (auto i: points) {
        if (AllPoints[i].x < AllPoints[min].x) min = i;
        if (AllPoints[i].x > AllPoints[max].x) max = i;
    }

    for (auto i: points) {
        if (i == min || i == max) continue;

        Vector ab = {AllPoints[max].x - AllPoints[min].x, AllPoints[max].y - AllPoints[min].y};
        Vector ap = {AllPoints[i].x - AllPoints[min].x, AllPoints[i].y - AllPoints[min].y};

        float prodV = prodVetorial2d(ab, ap);

        if (prodV > 0) C1.push_back(i);
        else if (prodV < 0) C2.push_back(i);
    }

    auto esq  = auxHull(C1, min, max);
    auto dir = auxHull(C2, max, min);

    hull.insert(hull.end(), esq.begin(), esq.end());
    hull.insert(hull.end(), dir.begin(), dir.end());

    return hull;
}

std::vector<int> auxHull(std::vector<int>& points, int a, int b) {
    if (points.empty()) return {a}; // se for a e b vai ficar com vertices repetidos

    std::vector<int> hull = {};

    int p = 0;
    float maxDist = -1.0f;

    for (auto i : points) {
        Vector ab = {AllPoints[b].x - AllPoints[a].x, AllPoints[b].y - AllPoints[a].y};
        Vector ap = {AllPoints[i].x - AllPoints[a].x, AllPoints[i].y - AllPoints[a].y};

        float dist = prodVetorial2d(ab, ap);

        if (dist > maxDist) {
            maxDist = dist;
            p = i;
        }
    }

    std::vector<int> C1;
    std::vector<int> C2;

    for (auto i : points) {
        if (i == p) continue;

        // esquerda de ap
        Vector ap = { AllPoints[p].x - AllPoints[a].x, AllPoints[p].y - AllPoints[a].y};
        Vector aq = {AllPoints[i].x - AllPoints[a].x, AllPoints[i].y - AllPoints[a].y};

        if (prodVetorial2d(ap, aq) > 0) {
            C1.push_back(i);
            continue;
        }

        // esquerda de pb
        Vector pb = {AllPoints[b].x - AllPoints[p].x, AllPoints[b].y - AllPoints[p].y};
        Vector pq = {AllPoints[i].x - AllPoints[p].x, AllPoints[i].y - AllPoints[p].y};

        if (prodVetorial2d(pb, pq) > 0) {
            C2.push_back(i);
        }
    }

    auto esq = auxHull(C1, a, p);
    auto dir = auxHull(C2, p, b);

    hull.insert(hull.end(), esq.begin(), esq.end());
    hull.insert(hull.end(), dir.begin(), dir.end());

    return hull;
}

void render(const Object &polygon, GLFWwindow* window) {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0f, 0.0f, 0.0f);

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

    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    for(const auto& p : polygon.convex_hull) {
        glVertex2f(AllPoints[p].x, AllPoints[p].y);
    }
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(8);

    if (partitionStart >= 0) {
        glBegin(GL_POINTS);
        glVertex2f(AllPoints[partitionStart].x, AllPoints[partitionStart].y);
        glEnd();
    }

    if (partitionEnd >= 0) {
        glBegin(GL_POINTS);
        glVertex2f(AllPoints[partitionEnd].x, AllPoints[partitionEnd].y);
        glEnd();
    }

    glColor3f(0.0f, 0.0f, 1.0f);

    if (partitionStart >= 0 && partitionEnd >= 0) {
        glBegin(GL_LINES);
        glVertex2f(AllPoints[partitionStart].x, AllPoints[partitionStart].y);
        glVertex2f(AllPoints[partitionEnd].x, AllPoints[partitionEnd].y);
        glEnd();
    }

    if (pointP >= 0) {
        Point A = AllPoints[partitionStart];
        Point B = AllPoints[partitionEnd];
        Point P = AllPoints[pointP];

        float abx = B.x - A.x;
        float aby = B.y - A.y;

        float apx = P.x - A.x;
        float apy = P.y - A.y;

        float dot = apx * abx + apy * aby;
        float ab2 = abx * abx + aby * aby;

        float t = dot / ab2;

        Point Q = {A.x + abx * t, A.y + aby * t};

        glColor3f(1.0f, 0.0f, 0.0f);

        glBegin(GL_LINES);

        glVertex2f(P.x, P.y);
        glVertex2f(Q.x, Q.y);

        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_POINTS);
        glVertex2f(AllPoints[pointP].x, AllPoints[pointP].y);
        glEnd();
    }

    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_POINTS);
    for(const auto& p : tempHull) {
        glVertex2f(AllPoints[p].x, AllPoints[p].y);
    }
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glPointSize(4);

    glBegin(GL_POINTS);
    for(const auto& p : polygon.points) {
        glVertex2f(AllPoints[p].x, AllPoints[p].y);
    }
    glEnd();

    glfwSwapBuffers(window);
}

std::vector<int> renderConvexHull(std::vector<int>& points) {
    if (points.size() <= 3) return points;

    std::vector<int> hull = {};
    std::vector<int> C1 = {};
    std::vector<int> C2 = {};

    int min = 0;
    int max = 0;

    for (auto i: points) {
        if (AllPoints[i].x < AllPoints[min].x) min = i;
        if (AllPoints[i].x > AllPoints[max].x) max = i;
    }

    partitionStart = min;
    partitionEnd = max;

    update();

    for (auto i: points) {
        if (i == min || i == max) continue;

        pointP = i;
        Vector ab = {AllPoints[max].x - AllPoints[min].x, AllPoints[max].y - AllPoints[min].y};
        Vector ap = {AllPoints[i].x - AllPoints[min].x, AllPoints[i].y - AllPoints[min].y};

        float prodV = prodVetorial2d(ab, ap);

        if (prodV > 0) C1.push_back(i);
        else if (prodV < 0) C2.push_back(i);
    }

    auto esq  = renderAuxHull(C1, min, max);
    auto dir = renderAuxHull(C2, max, min);

    hull.insert(hull.end(), esq.begin(), esq.end());
    hull.insert(hull.end(), dir.begin(), dir.end());

    return hull;
}

std::vector<int> renderAuxHull(std::vector<int>& points, int a, int b) {
    if (points.empty()) {
        tempHull.push_back(a);
        return {a};
    }

    std::vector<int> hull = {};

    partitionStart = a;
    partitionEnd = b;
    pointP = -1;

    update();

    int p = 0;
    float maxDist = -1.0f;

    for (auto i : points) {
        pointP = i;
        update();

        Vector ab = {AllPoints[b].x - AllPoints[a].x, AllPoints[b].y - AllPoints[a].y};
        Vector ap = {AllPoints[i].x - AllPoints[a].x, AllPoints[i].y - AllPoints[a].y};

        float dist = prodVetorial2d(ab, ap);

        if (dist > maxDist) {
            maxDist = dist;
            p = i;
        }
    }

    tempHull.push_back(p);

    std::vector<int> C1;
    std::vector<int> C2;

    for (auto i : points) {
        if (i == p) continue;

        Vector ap = { AllPoints[p].x - AllPoints[a].x, AllPoints[p].y - AllPoints[a].y};
        Vector aq = {AllPoints[i].x - AllPoints[a].x, AllPoints[i].y - AllPoints[a].y};

        if (prodVetorial2d(ap, aq) > 0)
        {
            C1.push_back(i);
            continue;
        }

        Vector pb = {AllPoints[b].x - AllPoints[p].x, AllPoints[b].y - AllPoints[p].y};
        Vector pq = {AllPoints[i].x - AllPoints[p].x, AllPoints[i].y - AllPoints[p].y};

        if (prodVetorial2d(pb, pq) > 0)
        {
            C2.push_back(i);
        }
    }

    auto esq = renderAuxHull(C1, a, p);
    auto dir = renderAuxHull(C2, p, b);

    hull.insert(hull.end(), esq.begin(), esq.end());
    hull.insert(hull.end(), dir.begin(), dir.end());

    return hull;
}