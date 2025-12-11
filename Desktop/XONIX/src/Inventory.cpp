#include "../include/Inventory.h"
#include <iostream>
#include <fstream>
#include <cstring>

Inventory::Inventory() : head(nullptr) {}

// Get current power-ups of a user
int Inventory::getPowerups(const string& username) {
    InvNode* cur = head;
    while (cur) {
        if (cur->username == username)
            return cur->count;
        cur = cur->next;
    }
    return 0; // user not found → zero power-ups
}

// Add power-ups to a user
void Inventory::addPowerups(const string& username, int count) {
    InvNode* cur = head;
    while (cur) {
        if (cur->username == username) {
            cur->count += count;
            return;
        }
        cur = cur->next;
    }
    // user not found → create new node
    InvNode* newNode = new InvNode(username, count);
    newNode->next = head;
    head = newNode;
}

// Use a power-up (decrease by 1). Returns true if successful.
bool Inventory::usePowerup(const string& username) {
    InvNode* cur = head;
    while (cur) {
        if (cur->username == username) {
            if (cur->count > 0) {
                cur->count--;
                return true;
            } else return false;
        }
        cur = cur->next;
    }
    return false; // user not found
}

// Load inventory from file: username,count per line
void Inventory::loadFromFile(const string& filename) {
    ifstream fin(filename.c_str());
    if (!fin.good()) return;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        size_t commaPos = line.find(',');
        if (commaPos == string::npos) continue;
        string uname = line.substr(0, commaPos);
        int cnt = atoi(line.substr(commaPos + 1).c_str());
        addPowerups(uname, cnt);
    }
    fin.close();
}

// Save inventory to file
void Inventory::saveToFile(const string& filename) {
    ofstream fout(filename.c_str());
    if (!fout.good()) return;
    InvNode* cur = head;
    while (cur) {
        fout << cur->username << "," << cur->count << "\n";
        cur = cur->next;
    }
    fout.close();
}
