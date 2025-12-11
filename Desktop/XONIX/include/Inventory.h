// Inventory.h
#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
using namespace std;

class Inventory {
public:
    Inventory();
    int getPowerups(const string& username);
    void addPowerups(const string& username, int count);
    bool usePowerup(const string& username);
    void saveToFile(const string& filename);
    void loadFromFile(const string& filename);

private:
    // Can be implemented as simple array or map linking username -> count
    struct InvNode {
        string username;
        int count;
        InvNode* next;
        InvNode(const string& u, int c) : username(u), count(c), next(nullptr) {}
    };
    InvNode* head;
};

#endif
