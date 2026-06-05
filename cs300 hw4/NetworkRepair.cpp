#include "NetworkRepair.h"
#include <string>
#include <vector>
#include <iostream>


using namespace std;

BinaryHeap ::BinaryHeap() : array(vector<RepairRequest>(1001)),
                            currentSize(0)
{}

bool BinaryHeap ::isEmpty() const
{
    return currentSize == 0;
}

void BinaryHeap ::insert(const RepairRequest& x)
{
    int hole = ++currentSize;
    for(; hole > 1 && x < array[hole/2]; hole /= 2) {
        array[hole] = array [hole/2];
    }
    array[hole] = x;
}

void BinaryHeap :: percolateDown(int hole) {
    int child;
    RepairRequest temp = array[hole];
    for (; hole* 2 <= currentSize; hole = child) {
        child = hole*2;
        if (child != currentSize && array[child +1] < array[child]) {child++;}
        if (array[child] < temp) {array[hole] = array[child];}
        else {break;}
    }
    array[hole] = temp;

}

void BinaryHeap :: percolateUp(int hole) {
    RepairRequest temp = array[hole];
    for(; hole>1 && temp < array[hole/2]; hole /=2) {
        array[hole] = array[hole/2];
    }
    array[hole] = temp;

}

RepairRequest BinaryHeap :: extractTop() {
    RepairRequest top = array[1];
    array[1] = array[currentSize--];
    percolateDown(1);
    return top;
}

void BinaryHeap :: update(string id, int newUrgency, int newCost) {
    for(int i = 1; i<= currentSize; i++) {
        if (array[i].id == id) {
            array[i].urgency = newUrgency;
            array[i].cost = newCost;

            percolateUp(i);
            percolateDown(i);
        }
    }
}


DSU :: DSU (int numElements) : s(numElements + 1), componentCount(numElements)
{
    for (int i= 0; i <s.size(); i++) {
        s[i] = -1;
    }
}

int DSU :: find(int x){
    if (s[x] < 0) {return x;}
    else {return s[x] = find(s[x]);}
}

void DSU :: unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY) {return;}
    if (s[rootY] < s[rootX]) {
        s[rootX] = rootY;
    }
    else {
        if (s[rootX] == s[rootY]) {s[rootX]--;}
        s[rootY] = rootX;
    }
    componentCount --;
}

bool DSU :: connected(int x, int y) {
    return find(x) == find(y);
}

int DSU :: getSize(int x) {
    return -s[find(x)];
}

int DSU :: getCount() {
    return componentCount;
}

Network_Repair :: Network_Repair(int n) 
                : dsu(n), heap(), totalCost(0) {}

void Network_Repair :: ADD_REPAIR(string id, int u, int v, int urgency, int cost) {
    for(int i = 0; i< usedIds.size(); i++) {
        if(usedIds[i] == id) return;
    }

    RepairRequest r;
    r.id = id;
    r.u = u;
    r.v = v;
    r.urgency = urgency;
    r.cost = cost;
    heap.insert(r);
}

void Network_Repair :: UPDATE_REPAIR(string id, int new_urgency, int new_cost){
    for(int i =0; i<usedIds.size(); i++) {
        if (usedIds[i] == id) {return;}
    }
    heap.update(id, new_urgency, new_cost);
}

void Network_Repair :: REPAIR_NEXT(){
    if (heap.isEmpty()) {
        cout << "No repairs pending." << "\n";
        return;
    }

    RepairRequest top = heap.extractTop();
    usedIds.push_back(top.id);

    if(!dsu.connected(top.u, top.v)) {
        dsu.unite(top.u,top.v);
        totalCost += top.cost;
        cout << "Repaired: " << top.id << "\n";
    }
    else {
        cout << "Skipped: " << top.id << endl;
    }

    cout << "Stations: " << top.u << "-" << top.v << endl;
    cout << "Components: " << dsu.getCount() << endl;
}

void Network_Repair :: CONNECTED(int u, int v){
    if (dsu.connected(u,v)) {
        cout<< "Connected " <<u<<" "<<v<<": YES"<< "\n";
    }
    else {
        cout<< "Connected " <<u<< " " <<v<<": NO"<< "\n";
    }
}

void Network_Repair :: COMPONENT_SIZE(int u) {
    cout << "Component size of "<< u<< ": " << dsu.getSize(u) << "\n";

}

void Network_Repair :: COMPONENT_COUNT() {
    cout << "Component count: " << dsu.getCount() << endl;
}

void Network_Repair :: TOTAL_COST() {
    cout << "Total cost: " << totalCost << endl;
}

void Network_Repair :: PRINT_PENDING() {
    cout << "Pending repairs:" << endl;

    if (heap.isEmpty()) {
        cout << "<Empty>" << endl;
        return;
    }

    vector<RepairRequest> temp;
    for(int i = 1; i <= heap.currentSize; i++) {
        temp.push_back(heap.array[i]);
    }

    for (int i = 1; i< temp.size (); i++) {
        RepairRequest key = temp[i];
        int j = i-1;
        while(j>= 0 && key < temp[j]){
            temp[j+1]= temp[j];
            j--;
        }
        temp[j+1]= key;
    }
    for(int i = 0; i<temp.size(); i++) {
        cout << temp[i].id << " " << temp[i].u << " " << temp[i].v << " " << "urgency=" << temp[i].urgency << " " << "cost=" << temp[i].cost << endl;
    }
}


void Network_Repair :: INITIAL_CONNECT(int u, int v){
    dsu.unite(u, v);
}