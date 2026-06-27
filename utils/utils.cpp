#include "utils.h"
#include <random>
#include <fstream>
#include <sstream>
#include <string>

std::mt19937 gen(std::random_device{}());
std::vector<Point> AllPoints;

int gerarPonto(float x, float y) {
    Point p;
    p.x = x;
    p.y = y;
    p.id = AllPoints.size();

    AllPoints.push_back(p);

    return p.id;
}

std::vector<int> gerarPontosAleatorios(int qtd, bool zAxis) {
    std::vector<int> pontos;

    std::uniform_real_distribution distX;
    std::uniform_real_distribution distY;
    std::uniform_real_distribution distZ;

    if (zAxis) {
        distX = std::uniform_real_distribution(SCREEN_MIN / 2, SCREEN_MAX / 2);
        distY = std::uniform_real_distribution(SCREEN_MIN / 2, SCREEN_MAX / 2);
        distZ = std::uniform_real_distribution(SCREEN_MIN / 2, SCREEN_MAX / 2);

    }
    else {
        distX = std::uniform_real_distribution(SCREEN_MIN, SCREEN_MAX);
        distY = std::uniform_real_distribution(SCREEN_MIN, SCREEN_MAX);
        distZ = std::uniform_real_distribution(SCREEN_MIN, SCREEN_MAX);
    }

    for(int i = 0; i < qtd; i++) {
        Point p;
        p.x = distX(gen);
        p.y = distY(gen);
        if (zAxis) p.z = distZ(gen);
        p.id = AllPoints.size();

        AllPoints.push_back(p);
        pontos.push_back(p.id);
    }

    return pontos;
}

std::vector<int> gerarPontosAleatoriosComDistMin(int qtd, float minDist) {
    std::vector<int> points;

    std::uniform_real_distribution<float> distX(SCREEN_MIN, SCREEN_MAX);
    std::uniform_real_distribution<float> distY(SCREEN_MIN, SCREEN_MAX);

    for (int i = 0; i < qtd; i++) {
        Point p;
        bool valid = false;
        int attempts = 0;

        while (!valid && attempts < qtd) {
            attempts++;

            p.x = distX(gen);
            p.y = distY(gen);
            p.z = 0;

            valid = true;

            for (const Point& q : AllPoints) {
                Vector pq = {q.x - p.x, q.y - p.y, q.z - p.z};

                if (norma(pq) < minDist) {
                    valid = false;
                    break;
                }
            }
        }

        if (!valid) continue;

        p.id = AllPoints.size();
        AllPoints.push_back(p);
        points.push_back(p.id);
    }

    return points;
}

float prodVetorial2d(Vector a, Vector b) {
    return (a.x * b.y) - (a.y * b.x);
}

Vector prodVetorial(Vector a, Vector b) {
    return {
        (a.y * b.z) - (a.z * b.y),
        (a.z * b.x) - (a.x * b.z),
        (a.x * b.y) - (a.y * b.x)
    };
}

float norma(Vector a) {
    return sqrt((a.x * a.x) + (a.y * a.y) + (a.z * a.z));
}

float prodEscalar(Vector a, Vector b) {
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

bool ccw(Vector a, Vector b) {
    return prodVetorial2d(a, b) > 0.0f;
}

bool cw(Vector a, Vector b) {
    return prodVetorial2d(a, b) < 0.0f;
}

bool edgeFind(Face& f, Edge e) {
    return (f.a == e.a || f.b == e.a || f.c == e.a) && (f.a == e.b || f.b == e.b || f.c == e.b);
}

std::vector<Object> carregarOBJ(const std::string& caminhoArquivo) {
    std::ifstream file(caminhoArquivo);
    std::vector<Object> objects;

    if (!file.is_open()) return objects;

    std::string linha;
    Object* currentObject = nullptr;

    while (std::getline(file, linha)) {
        if (linha.empty() || linha[0] == '#') continue;

        if (linha.rfind("g ", 0) == 0) {
            std::istringstream iss(linha);

            char lixo;
            std::string nome;
            iss >> lixo >> nome;

            Object obj;
            obj.name = nome;
            obj.color = {0.8f, 0.8f, 1.0f};

            objects.push_back(obj);
            currentObject = &objects.back();

            continue;
        }

        if (linha.rfind("v ", 0) == 0) {
            if (currentObject == nullptr)
                continue;

            std::istringstream iss(linha);

            char lixo;
            Point p;
            iss >> lixo >> p.x >> p.y >> p.z;

            int idEncontrado = -1;

            for (const Point& existing : AllPoints) {
                if (existing.x == p.x && existing.y == p.y && existing.z == p.z) {
                    idEncontrado = existing.id;
                    break;
                }
            }

            if (idEncontrado != -1) currentObject->points.push_back(idEncontrado);
            else {
                p.id = AllPoints.size();
                AllPoints.push_back(p);
                currentObject->points.push_back(p.id);
            }
        }

        if (linha.rfind("c ", 0) == 0) {
            if (currentObject == nullptr) continue;

            std::istringstream iss(linha);
            char lixo;
            Color cor;

            if (iss >> lixo >> cor.r >> cor.g >> cor.b) {
                currentObject->color = cor;
            }
        }

    }

    return objects;
}

void exportarOBJ(const std::string& caminhoArquivo, const std::vector<Object>& objects, bool exportHull, bool exportTriangulation) {
    std::ofstream file(caminhoArquivo);

    if (!file.is_open()) return;

    file << "o Theme\n";

    for (const auto& object : objects) {
        file << "g " << object.name << "\n";

        for (int p : object.points) {
            const Point& temp = AllPoints[p];
            file << "v " << temp.x << " " << temp.y << " " << "0.000000\n";
        }

        if (exportHull) {
            file << "f ";

            for (int p : object.convex_hull){
                file << AllPoints[p].id + 1 << " ";
            }
        }

        if (exportTriangulation) {
            for (const Face &f : object.triangulation) {
                file << "f ";

                file << AllPoints[f.a].id + 1 << " ";
                file << AllPoints[f.b].id + 1 << " ";
                file << AllPoints[f.c].id + 1 << "\n";
            }
        }

        file << "\n\n";
    }

    file.close();
}

Vector circumcenter(Vector a, Vector b, Vector c) {
    float ax = a.x, ay = a.y;
    float bx = b.x, by = b.y;
    float cx = c.x, cy = c.y;

    float a2 = prodEscalar(a, a);
    float b2 = prodEscalar(b, b);
    float c2 = prodEscalar(c, c);

    float d = 2.0f * prodVetorial2d({ax - cx, ay - cy}, {bx - cx, by - cy});

    if (fabs(d) < 1e-6f) return {0, 0};

    float ux = prodVetorial2d({a2 - c2, ay - cy}, {b2 - c2, by - cy}) / d;
    float uy = prodVetorial2d({ax - cx, a2 - c2}, {bx - cx, b2 - c2}) / d;

    return {ux, uy};
}

void drawDelaunayCircle(Vector a, Vector b, Vector c, int resolution) {
    Vector center = circumcenter(a, b, c);

    float radius = norma({center.x - a.x, center.y - a.y});

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < resolution; i++) {
        float t = (2.0f * M_PI * i) / resolution;
        float x = center.x + radius * cosf(t);
        float y = center.y + radius * sinf(t);

        glVertex2f(x, y);
    }

    glEnd();
}

void printPoints(std::vector<int>& points) {
    glBegin(GL_POINTS);
    for (auto p : points) {
        glVertex2f(AllPoints[p].x, AllPoints[p].y);
    }
    glEnd();
}

void printPolygon(std::vector<int>& points, std::vector<Face>& triangulation, Color c, bool showColor, bool showTriangulation, bool showDelaunayCircles) {
    if (showColor) glColor3f(c.r, c.g, c.b);
    else glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_POLYGON);
    for (auto p : points) {
        glVertex2f(AllPoints[p].x, AllPoints[p].y);
    }
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    for (auto p : points) {
        glVertex2f(AllPoints[p].x, AllPoints[p].y);
    }
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);

    if (showDelaunayCircles) {
        glColor3f(0.0f, 0.0f, 1.0f);
        for (const auto &f: triangulation) {
            Vector a = {AllPoints[f.a].x, AllPoints[f.a].y};
            Vector b = {AllPoints[f.b].x, AllPoints[f.b].y};
            Vector c = {AllPoints[f.c].x, AllPoints[f.c].y};

            drawDelaunayCircle(a, b, c, 100);
        }
    }

    if (showTriangulation) {
        glColor3f(1.0f, 0.0f, 0.0f);
        for (const auto &f: triangulation) {
            glBegin(GL_LINE_LOOP);
            glVertex2f(AllPoints[f.a].x, AllPoints[f.a].y);
            glVertex2f(AllPoints[f.b].x, AllPoints[f.b].y);
            glVertex2f(AllPoints[f.c].x, AllPoints[f.c].y);
            glEnd();
        }
    }
}

void printObject(Object object, float angle, bool showColors, bool showTriangulation, bool showDelaunayCircles, bool showInternalPoints) {
    if (object.name == "Pa") {
        for (int i = 0; i < 4; i++) {
            glPushMatrix();
            glRotatef(angle + (i * 90.0f), 0.0f, 0.0f, 1.0f);
            printPolygon(object.convex_hull, object.triangulation, object.color, showColors, showTriangulation, showDelaunayCircles);
            glColor3f(0.6f, 0.0f, 0.0f);
            if (showInternalPoints) printPoints(object.points);
            glPopMatrix();
        }
    } else if (object.name == "PaCentro") {
        glPushMatrix();
        glRotatef(angle, 0.0f, 0.0f, 1.0f);
        printPolygon(object.convex_hull, object.triangulation, object.color, showColors, showTriangulation, showDelaunayCircles);
        glColor3f(0.6f, 0.0f, 0.0f);
        if (showInternalPoints) printPoints(object.points);
        glPopMatrix();
    } else {
        printPolygon(object.convex_hull, object.triangulation, object.color, showColors, showTriangulation, showDelaunayCircles);
        glColor3f(0.6f, 0.0f, 0.0f);
        if (showInternalPoints) printPoints(object.points);
    }
}