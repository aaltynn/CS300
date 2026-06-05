#include "Quadtree.h"
#include <iostream>
#include <cmath>

using namespace std;

TreeNode* Quadtree::insert(TreeNode* tree, TreeNode* node) {
    if (tree == nullptr) {return node; }

    if (node->x >= tree->x && node->y < tree->y) {
        tree->SE = insert(tree->SE, node);
        tree->SE->parent = tree;
    }
    else if (node->x < tree->x && node->y < tree->y) {
        tree->SW = insert(tree->SW, node);
        tree->SW->parent = tree;
    }
    else if (node->x >= tree->x && node->y >= tree->y) {
        tree->NE = insert(tree->NE, node);
        tree->NE->parent = tree;
    }
    else {
        tree->NW = insert(tree->NW, node);
        tree->NW->parent = tree;
    }

    return tree;
}

void Quadtree::add(string id, double x, double y) {
    if (find(root, id) == nullptr) {
        TreeNode* newNode = new TreeNode(id, x, y);
        root = insert(root, newNode);
    }
}

void Quadtree::pretty_print(TreeNode* node) {
    if (node == nullptr) { 
        return;}
    cout << node->id << "\n";
    pretty_print(node->SE);
    pretty_print(node->SW);
    pretty_print(node->NE);
    pretty_print(node->NW);
}

void Quadtree::print() {
    cout << "Tree:\n";
    if (root == nullptr) {
        cout << "<Empty>" << endl;
    }
    else {
        pretty_print(root);
    }
}

double Quadtree::minDistToRegion(double qx, double qy, double nx, double ny, int quad) {
    double dx = 0;
    double dy = 0;

 
    if (quad == 0 || quad == 2) {       
        if (qx < nx) dx = nx - qx;
    } else {                             
        if (qx > nx) dx = qx - nx;
    }

 
    if (quad == 0 || quad == 1) {      
        if (qy > ny) dy = qy - ny;
    } else {                            
        if (qy < ny) dy = ny - qy;
    }

    return sqrt(dx * dx + dy * dy);
}


NodeList* Quadtree::collectPreorder(TreeNode* node) {
    if (!node) {return nullptr; }

    NodeList* head = new NodeList(node);
    NodeList* tail = head;

    NodeList* se = collectPreorder(node->SE);
    if (se) {
        tail->next = se;
        while (tail->next) tail = tail->next;
    }

    NodeList* sw = collectPreorder(node->SW);
    if (sw) {
        tail->next = sw;
        while (tail->next) tail = tail->next;
    }

    NodeList* ne = collectPreorder(node->NE);
    if (ne) {
        tail->next = ne;
        while (tail->next) tail = tail->next;
    }

    NodeList* nw = collectPreorder(node->NW);
    if (nw) {
        tail->next = nw;
        while (tail->next) tail = tail->next;
    }

    return head;
}

TreeNode* Quadtree::find(TreeNode* node, string id) {
    if (node == nullptr) {return nullptr;} 
    if (node->id == id)  {return node;  }
    TreeNode* res = find(node->NE, id);
    if (res) { return res; }
    res = find(node->NW, id);
    if (res)  {return res; }
    res = find(node->SW, id);
    if (res){ return res;}
    res = find(node->SE, id);
    return res;
}

void Quadtree::collectWithinRadius(TreeNode* node, double qx, double qy, double radius, string& inRange, string& visited) {
    if (node == nullptr) {return;}

    if (!visited.empty()){ 
        visited.append(",");
    } 
    visited.append(node->id);

    double dist = sqrt((node->x - qx) * (node->x - qx) + (node->y - qy) * (node->y - qy));
    if (dist <= radius) {
    if (!inRange.empty()){
        inRange.append(",");
    } 
        inRange.append(node->id);
    }

    if (node->SE && minDistToRegion(qx, qy, node->x, node->y, 0) <= radius) {
        collectWithinRadius(node->SE, qx, qy, radius, inRange, visited);
    }
    if (node->SW && minDistToRegion(qx, qy, node->x, node->y, 1) <= radius) {
        collectWithinRadius(node->SW, qx, qy, radius, inRange, visited);
    }
    if (node->NE && minDistToRegion(qx, qy, node->x, node->y, 2) <= radius) {
        collectWithinRadius(node->NE, qx, qy, radius, inRange, visited);
    }
    if (node->NW && minDistToRegion(qx, qy, node->x, node->y, 3) <= radius) {
        collectWithinRadius(node->NW, qx, qy, radius, inRange, visited);
    }
}

NearestResult Quadtree::findNearest(TreeNode* node, double qx, double qy, NearestResult best, string& visited) {
    if (node == nullptr) {return best;}

    if (visited != "") {visited += ",";} 
    visited += node->id;

    double dist = sqrt((node->x - qx) * (node->x - qx) + (node->y - qy) * (node->y - qy));
    if (best.id == "" || dist < best.dist) {
        best.id = node->id;
        best.dist = dist;
    }

    if (node->SE && minDistToRegion(qx, qy, node->x, node->y, 0) <= best.dist) {
        best = findNearest(node->SE, qx, qy, best, visited);
    }
       
    if (node->SW && minDistToRegion(qx, qy, node->x, node->y, 1) <= best.dist) {
        best = findNearest(node->SW, qx, qy, best, visited);
    }
   
    if (node->NE && minDistToRegion(qx, qy, node->x, node->y, 2) <= best.dist) {
        best = findNearest(node->NE, qx, qy, best, visited);
    }
       
    if (node->NW && minDistToRegion(qx, qy, node->x, node->y, 3) <= best.dist) {
        best = findNearest(node->NW, qx, qy, best, visited);
    }
        

    return best;
}

void Quadtree::nearest(double x, double y) {
    if (root == nullptr) {
        cout << "Nearest: <None>" << endl;
        cout << "Visited:" << endl;
        return;
    }

    string visited = "";
    NearestResult best;
    best.id = "";
    best.dist = 0;

    best = findNearest(root, x, y, best, visited);

    cout << "Nearest: " << best.id << endl;
    if (visited != "") {
         cout << "Visited: " << visited << endl;
    }    
    else {
        cout << "Visited:" << endl;
    }
}

void Quadtree::appendList(NodeList*& collected, NodeList*& tail, NodeList* newList) {
    if (!newList)  {return;}
    if (!collected) {
        collected = newList;
    }

    else {
        tail->next = newList;
    }

    tail = newList;
    while (tail->next) {
        tail = tail->next; }
}

void Quadtree::remove(string id) {
    TreeNode* node = find(root, id);
    if (node == nullptr) {return;} 

    NodeList* collected = nullptr;
    NodeList* tail = nullptr;

    appendList(collected, tail, collectPreorder(node->SE));
    appendList(collected, tail, collectPreorder(node->SW));
    appendList(collected, tail, collectPreorder(node->NE));
    appendList(collected, tail, collectPreorder(node->NW));

    TreeNode* parent = node->parent;
    TreeNode** childPtr = nullptr;

    if (parent != nullptr) {
        if (parent->SE == node) {
            childPtr = &parent->SE;
         }

        else if  (parent->SW == node) {
            childPtr = &parent->SW;
        }

        else if (parent->NE == node)  {
            childPtr = &parent->NE;
        }
        else if  (parent->NW == node) {
           childPtr = &parent->NW; 
        }

    }

    delete node;

    TreeNode* newRoot = nullptr;
    NodeList* curr = collected;
    while (curr) {
        curr->node->NE = curr->node->NW = curr->node->SE = curr->node->SW = curr->node->parent = nullptr;
        newRoot = insert(newRoot, curr->node);
        NodeList* temp = curr;
        curr = curr->next;
        delete temp;
    }

    if (parent == nullptr) {
        root = newRoot;
        if (root) {
             root->parent = nullptr;
        }
    } else if (childPtr) {
        *childPtr = newRoot;
        if (newRoot) {
            newRoot->parent = parent;
        } 
    }
}

void Quadtree::request(double x, double y, double radius) {
    string inRange, visited;
    collectWithinRadius(root, x, y, radius, inRange, visited);

    if (inRange.empty()) {
        cout << "InRange: <None>" << endl;
    }
    else {
        cout << "InRange: " << inRange << endl;
    }

    if (visited.empty()) {
        cout << "Visited:" << endl;
    }
    else {
        cout << "Visited: " << visited << endl;
    }
}



