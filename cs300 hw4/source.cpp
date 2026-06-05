#include "NetworkRepair.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main () {
    ifstream s("network.txt");
    int N, M;
    s>> N>>M;

    Network_Repair nr(N);

    for (int i=0; i<M; i++) {
        int u, v;
        s>>u>>v;
        nr.INITIAL_CONNECT(u,v);
        
    }
    s.close();

    ifstream ops("operations.txt");
    string op;

    while(ops>> op) {
        if (op == "ADD_REPAIR") {
            string id;
            int u, v, urgency, cost;
            ops >> id >> u >> v >> urgency >> cost;
            nr.ADD_REPAIR(id, u , v , urgency , cost);
        }
        else if (op == "UPDATE_REPAIR") {
            string id;
            int new_urgency, new_cost;
            ops >> id >> new_urgency >> new_cost;
            nr.UPDATE_REPAIR(id, new_urgency, new_cost);
        }
        else if (op == "PRINT_PENDING") {
            nr.PRINT_PENDING();
        }
        else if (op == "REPAIR_NEXT") {
            nr.REPAIR_NEXT();
        }
        else if (op == "CONNECTED") {
            int u, v;
            ops >> u>> v;
            nr.CONNECTED(u,v);
        }
        else if (op == "COMPONENT_SIZE") {
            int u;
            ops >> u;
            nr.COMPONENT_SIZE(u);
        }
        else if (op == "COMPONENT_COUNT") {
            nr.COMPONENT_COUNT();
        }
        else if (op == "TOTAL_COST") {
            nr.TOTAL_COST();
        }
    }
    ops.close();

    return 0;

}
