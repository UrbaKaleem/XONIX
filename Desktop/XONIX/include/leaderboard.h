#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

const int MAX_TOP = 10;



// Leaderboard entry structure
struct LBEntry {
    string username;
    int score;
    
    // Constructor for easy initialization
    LBEntry() : username(""), score(0) {}
    LBEntry(string user, int sc) : username(user), score(sc) {}
};

class Leaderboard {
private:
    LBEntry heap[MAX_TOP + 1];  // 1-based indexing for easier parent/child calculation
    int size;

    // Heap maintenance operations
    void heapifyDown(int i);
    void heapifyUp(int i);
    
    // Helper functions for heap navigation
    int parent(int i) { return i / 2; }
    int leftChild(int i) { return 2 * i; }
    int rightChild(int i) { return 2 * i + 1; }
    
    // Find player in heap
    int findPlayer(string username);
    
    // Replace minimum (root) with new entry
    void replaceMin(string username, int score);

public:
    Leaderboard();

    // File operations
    void loadFromFile();
    void saveToFile();

    // Core leaderboard operations
    void addScore(string username, int score);
    void updatePlayerScore(string username, int newScore);
    
    // Display operations
    void printLeaderboard();
    void displaySorted();
    
    // Utility functions
    bool isFull() { return size == MAX_TOP; }
    bool isEmpty() { return size == 0; }
    int getSize() { return size; }
    int getMinScore();
    bool isInLeaderboard(string username);
    std::vector<LBEntry> getTopSorted(); 
        int getPlayerScore(const std::string& username);


};

#endif