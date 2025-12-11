#ifndef MATCHMAKING_H
#define MATCHMAKING_H

#include "Player.h"
#include "leaderboard.h"

// Node in the matchmaking heap
struct MMNode {
    int playerIndex; // index in Player array
    int priority;    // e.g., score or skill
};

class Matchmaking {
private:
    MMNode* heap;
    int size;
    int capacity;

    void heapifyUp(int idx);
    void heapifyDown(int idx);
    void resize(int newCap);

public:
    Matchmaking(int initCap = 16);
    ~Matchmaking();

    // Basic priority queue operations
    void enqueue(int playerIndex, int priority);
    bool isEmpty() const;
    MMNode dequeue();
    void clear();
    void debugPrint() const;

    // PDF-required: automatic matchmaking in pairs
    void processMatches(Player* players, Leaderboard* lb);
};

#endif
