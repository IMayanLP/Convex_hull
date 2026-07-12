#include "convexHull.h"
#include <functional>

extern Edge selectedEdge;
extern int testedPoint;
extern bool findBestPoint;
extern std::vector<Face> tempTriangulation;

std::vector<Face> delaunayTriangulation(std::vector<int>&, std::vector<int>&);
std::vector<Face> delaunayTriangulationByTheHull(std::vector<int>&, std::vector<int>&);
Face findFirstTriangle(std::vector<int>&, std::vector<int>&);
bool sameFace(Face, Face);
int countAdj(std::vector<Face>&, Edge);
bool edgeInHull(std::vector<int>&, Edge);

bool isDelaunay(std::vector<Face>&, std::vector<int>&);
bool inCircle(int, int, int, int);

std::vector<Face> viewDelaunayTriangulation(std::vector<int>&, std::vector<int>&);
std::vector<Face> viewDelaunayTriangulationByTheHull(std::vector<int>&, std::vector<int>&);
void renderTriangulation(const Object&, GLFWwindow*);

// Para testes
std::vector<Face> arbitraryTriangulation(std::vector<int>&, std::vector<int>&);
bool pointInTriangle(int, int, int, int);