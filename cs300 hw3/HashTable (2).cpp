#include "HashTable.h"
#include <iostream>
#include <fstream>



void printEncoded(const int rows[]) {
    cout << "[";
    for (int i = 0; i < QR_SIZE; i++) {
        cout << rows[i];
        if (i + 1 < QR_SIZE) {
            cout << ", "; 
        }
    }
    cout << "]";
}

void readQRFile(const string& filename, int encoded[]) {
    ifstream fin(filename);
    string line;
    for (int i = 0; i < QR_SIZE; i++) {
        getline(fin, line);
        int val = 0;
        for (char c : line) {
            val = val * 2 + (c - '0');
        }
        encoded[i] = val;
    }
}

int hashFunction(const int rows[], int tableSize) {
    int hashVal = 0;
    int prime = 31;
    for (int i = 0; i < QR_SIZE; i++){
        hashVal = (hashVal * prime + rows[i]) % tableSize;
    }
    return hashVal;
}


HashTable::HashTable(int size) : array(size), currentSize(0) {
    for (int i = 0; i < size; i++) {
        array[i].info = EMPTY; 
    }
}


void HashTable::insert(const int x[]) {
    int hashVal = hashFunction(x, array.size());
    int sz = (int)array.size();
    int pos = hashVal;
    int probes = 0;

    while (array[pos].info == ACTIVE) {
        pos = (pos + 1) % sz;
        probes++;
    }

    for (int i = 0; i < QR_SIZE; i++){
        array[pos].element[i] = x[i];
    }
    array[pos].info = ACTIVE;
    currentSize++;

    cout << "INSERT -> ";
    printEncoded(x);
    cout << " | hash=" << hashVal << " probes=" << probes << " pos=" << pos << "\n";
}


void HashTable::remove(const int x[]) {
    int hashVal = hashFunction(x, array.size());
    int sz = (int)array.size();
    int pos = hashVal;
    int probes = 0;

    for (int i = 0; i < sz; i++) {
        if (array[pos].info == EMPTY) return;
        if (array[pos].info == ACTIVE) {
            bool match = true;
            for (int j = 0; j < QR_SIZE; j++) {
                if (array[pos].element[j] != x[j]) {
                    match = false; 
                    break;
                } 
            }
            if (match) {
                array[pos].info = DELETED;
                currentSize--;
                cout << "REMOVE -> ";
                printEncoded(x);
                cout << " | hash=" << hashVal << " probes=" << probes << " pos=" << pos << " | QR removed from the system.\n";
                return;
            }
        }
        pos = (pos + 1) % sz;
        probes++;
    }
}


bool HashTable::find(const int x[]) const {
    int hashVal = hashFunction(x, array.size());
    int sz = (int)array.size();
    int pos = hashVal;
    int probes = 0;

    for (int i = 0; i < sz; i++) {
        if (array[pos].info == EMPTY) {
            cout << "Found -> ";
            printEncoded(x);
            cout << " | hash=" << hashVal << " probes=" << probes << " pos=-1 | Authorization Denied\n";
            return false;
        }
        if (array[pos].info == ACTIVE) {
            bool match = true;
            for (int j = 0; j < QR_SIZE; j++) {
                if (array[pos].element[j] != x[j]) {
                    match = false; 
                    break;
                } 
            }
            if (match) {
                cout << "Found -> ";
                printEncoded(x);
                cout << " | hash=" << hashVal << " probes=" << probes << " pos=" << pos << " | Authorization Granted\n";
                return true;
            }
        }
        pos = (pos + 1) % sz;
        probes++;
    }


    cout << "Found -> ";
    printEncoded(x);
    cout << " | hash=" << hashVal << " probes=" << probes << " pos=-1 | Authorization Denied\n";
    return false;
}
