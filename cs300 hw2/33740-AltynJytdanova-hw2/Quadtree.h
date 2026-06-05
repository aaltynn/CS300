#ifndef QUADTREE_H
#define QUADTREE_H

#include <string>

using namespace std;

struct TreeNode {
    string id;
    double x, y;
    TreeNode* NE;
    TreeNode* NW;
    TreeNode* SW;
    TreeNode* SE;
    TreeNode* parent;

    TreeNode(string id, double x, double y, TreeNode* p = nullptr)
        : id(id), x(x), y(y), NE(nullptr), NW(nullptr), SW(nullptr), SE(nullptr), parent(p) {}
};

struct NearestResult {
    string id;
    double dist;
};

struct NodeList {
    TreeNode* node;
    NodeList* next;

    NodeList(TreeNode* n, NodeList* nxt = nullptr) : node(n), next(nxt) {}
};

class Quadtree {
private:
    TreeNode* root;
    double maxX, maxY;

    TreeNode* insert(TreeNode* node, string id, double x, double y);
    void pretty_print(TreeNode* node);
    TreeNode* find(TreeNode* node, string id);
    void collectWithinRadius(TreeNode* node, double qx, double qy, double radius, string& inRange, string& visited);
    NearestResult findNearest(TreeNode* node, double qx, double qy, NearestResult currentMin, string& visited);
    double minDistToRegion(double qx, double qy, double nx, double ny, int quad);
    NodeList* collectPreorder(TreeNode* node);
    TreeNode* insert(TreeNode* tree, TreeNode* node);

public:
    Quadtree(double maxX, double maxY) : root(nullptr), maxX(maxX), maxY(maxY) {}

    void add(string id, double x, double y);
    void print();
    void remove(string id);
    void request(double x, double y, double radius);
    void nearest(double x, double y);
    void appendList(NodeList*& collected, NodeList*& tail, NodeList* newList);
};

#endif