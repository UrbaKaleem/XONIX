#include "../include/Matchmaking.h"
#include "../include/Player.h"
#include "../include/leaderboard.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Matchmaking::Matchmaking(int initCap) : capacity(initCap), size(0) {
    if (capacity < 8) capacity = 8;
    heap = new MMNode[capacity + 1]; // 1-based
}

Matchmaking::~Matchmaking() {
    delete[] heap;
}

void Matchmaking::resize(int newCap) {
    if (newCap <= capacity) return;
    MMNode* newArr = new MMNode[newCap + 1];
    for (int i = 1; i <= size; ++i)
        newArr[i] = heap[i];
    delete[] heap;
    heap = newArr;
    capacity = newCap;
}

void Matchmaking::heapifyUp(int idx) {
    while (idx > 1) {
        int parent = idx / 2;
        if (heap[parent].priority < heap[idx].priority) {
            std::swap(heap[parent], heap[idx]);
            idx = parent;
        } else break;
    }
}

void Matchmaking::heapifyDown(int idx) {
    while (true) {
        int left = idx * 2;
        int right = left + 1;
        int largest = idx;

        if (left <= size && heap[left].priority > heap[largest].priority) largest = left;
        if (right <= size && heap[right].priority > heap[largest].priority) largest = right;

        if (largest != idx) {
            std::swap(heap[idx], heap[largest]);
            idx = largest;
        } else break;
    }
}

void Matchmaking::enqueue(int playerIndex, int priority) {
    // prevent duplicates
    for (int i = 1; i <= size; i++) {
        if (heap[i].playerIndex == playerIndex) return;
    }

    if (size + 1 > capacity) resize(capacity * 2);
    size++;
    heap[size].playerIndex = playerIndex;
    heap[size].priority = priority;
    heapifyUp(size);
}

bool Matchmaking::isEmpty() const { return size == 0; }

MMNode Matchmaking::dequeue() {
    if (size == 0) {
        std::cerr << "Error: dequeue called on empty queue\n";
        return MMNode{-1, -1};
    }
    MMNode top = heap[1];
    heap[1] = heap[size--];
    heapifyDown(1);
    return top;
}

void Matchmaking::clear() {
    size = 0;
}

void Matchmaking::debugPrint() const {
    std::cout << "Queue size=" << size << ":\n";
    for (int i = 1; i <= size; ++i)
        std::cout << " idx=" << heap[i].playerIndex << " pri=" << heap[i].priority << "\n";
}

// ========================================
// PDF-required automatic match processing
// ========================================
void Matchmaking::processMatches(Player* players, Leaderboard* lb) {
    std::cout << "\n--- Processing Matches ---\n";
    while (size >= 2) {
        MMNode p1 = dequeue();
        MMNode p2 = dequeue();

        // Simple demo: simulate match scores
        int score1 = rand() % 100 + 1; // 1-100 points
        int score2 = rand() % 100 + 1;

        players[p1.playerIndex].setScore(players[p1.playerIndex].getScore() + score1);
        players[p2.playerIndex].setScore(players[p2.playerIndex].getScore() + score2);

        // Update leaderboard
        lb->addScore(players[p1.playerIndex].getUsername(), players[p1.playerIndex].getScore());
        lb->addScore(players[p2.playerIndex].getUsername(), players[p2.playerIndex].getScore());

        // Print match result
        std::cout << "Match: " << players[p1.playerIndex].getUsername()
                  << " vs " << players[p2.playerIndex].getUsername() << "\n";
        std::cout << "  Scores: " << score1 << " - " << score2 << "\n";
    }

    if (!isEmpty()) {
        MMNode remaining = dequeue();
        std::cout << "Player waiting for next match: "
                  << players[remaining.playerIndex].getUsername() << "\n";
    }
}
