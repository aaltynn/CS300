#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <string>

using namespace std;



const int QR_SIZE = 8;

void readQRFile(const string& filename, int encoded[]);
void printEncoded(const int rows[]);
int hashFunction(const int rows[], int tableSize);

class HashTable {
public:
    enum EntryType { ACTIVE, EMPTY, DELETED };

    explicit HashTable(int size = 25);

    void insert(const int x[]);
    void remove(const int x[]);
    bool find(const int x[]) const;

private:
    struct HashEntry {
        int element[QR_SIZE];
        EntryType info;
        HashEntry() : info(EMPTY) {}
    };

    vector<HashEntry> array;
    int currentSize;
};

#endif