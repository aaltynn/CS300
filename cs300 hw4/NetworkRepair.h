#ifndef NETWORKREPAIR_H
#define NETWORKREPAIR_H

#include <vector>
#include <string>
using namespace std;

struct RepairRequest {
    string id;
    int u, v;
    int urgency;
    int cost;

    bool operator<(const RepairRequest& other) const {
        if (urgency != other.urgency) { return urgency> other.urgency;}
        if (cost != other.cost) {return cost< other.cost;}
        return id < other.id;
    }
};
 
class Network_Repair;

class DSU {
 
public:
    explicit DSU(int numElements);
    int find(int x);
    void unite(int x, int y);
    bool connected(int x, int y);
    int getSize(int x);
    int getCount();
private:
    vector<int> s;
    int componentCount;
friend class Network_Repair;
};

class BinaryHeap {
    friend class Network_Repair;
private:
    vector<RepairRequest> array;
    int currentSize;
public:
    BinaryHeap();
    void insert(const RepairRequest & x);
    RepairRequest extractTop();
    void update(string id, int new_urgency, int new_cost);
    bool isEmpty() const;
    void percolateDown(int hole);
    void percolateUp(int x);

};

class Network_Repair {
    private:
    DSU dsu;
    BinaryHeap heap;
    int totalCost;
    vector<string> usedIds;
    public:
    Network_Repair(int n);
    void ADD_REPAIR(string id, int u, int v, int urgency, int cost);
    void UPDATE_REPAIR(string id, int new_urgency, int new_cost);
    void PRINT_PENDING();
    void REPAIR_NEXT();
    void CONNECTED(int u, int v);
    void COMPONENT_SIZE(int u);
    void COMPONENT_COUNT();
    void TOTAL_COST();
    void INITIAL_CONNECT(int u, int v);
};




#endif