#include "Quadtree.h"
#include <iostream>
#include <fstream>

using namespace std;

int main() {
    double maxX, maxY;
    string id;
    double x, y;
    string op;

   
    ifstream drivers("drivers.txt");
    if (!drivers) {
        cerr << "Cannot open drivers.txt" << endl;
        return 1;
    }
    drivers >> maxX >> maxY;

  
    Quadtree qt(maxX, maxY);
    while (drivers >> id >> x >> y) {
        qt.add(id, x, y);
    }
    drivers.close();


    ifstream ops("operations.txt");
    if (!ops) {
        cerr << "Cannot open operations.txt" << endl;
        return 1;
    }

    while (ops >> op) {
        if (op == "PRINT") {
            qt.print();
        }
        else if (op == "ADD") {
            ops >> id >> x >> y;
            qt.add(id, x, y);
        }
        else if (op == "REMOVE") {
            ops >> id;
            qt.remove(id);
        }
        else if (op == "REQUEST") {
            double radius;
            ops >> x >> y >> radius;
            qt.request(x, y, radius);
        }
        else if (op == "NEAREST") {
            ops >> x >> y;
            qt.nearest(x, y);
        }
    }
    ops.close();

    return 0;
}