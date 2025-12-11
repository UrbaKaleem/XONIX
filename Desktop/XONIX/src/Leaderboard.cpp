#include "leaderboard.h"
#include <algorithm>
#include <iomanip>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

// Constructor - Initialize empty leaderboard
Leaderboard::Leaderboard() : size(0) {
    for (int i = 0; i <= MAX_TOP; i++) {
        heap[i] = LBEntry();
    }
}
int Leaderboard::getPlayerScore(const std::string& username) {
    int index = findPlayer(username);
    if (index != -1)
        return heap[index].score;
    return 0;  // or -1 if you prefer indicating "not found"
}

// ==================== HEAP OPERATIONS ====================

void Leaderboard::heapifyDown(int i) {
    int smallest = i;
    int left = leftChild(i);
    int right = rightChild(i);
    
    if (left <= size && heap[left].score < heap[smallest].score) {
        smallest = left;
    }
    if (right <= size && heap[right].score < heap[smallest].score) {
        smallest = right;
    }
    
    if (smallest != i) {
        swap(heap[i], heap[smallest]);
        heapifyDown(smallest);
    }
}

void Leaderboard::heapifyUp(int i) {
    while (i > 1 && heap[parent(i)].score > heap[i].score) {
        swap(heap[i], heap[parent(i)]);
        i = parent(i);
    }
}

int Leaderboard::findPlayer(string username) {
    for (int i = 1; i <= size; i++) {
        if (heap[i].username == username) {
            return i;
        }
    }
    return -1;
}

void Leaderboard::replaceMin(string username, int score) {
    heap[1] = LBEntry(username, score);
    heapifyDown(1);

    // Save immediately after replacement
    saveToFile();
}

int Leaderboard::getMinScore() {
    if (isEmpty()) return 0;
    return heap[1].score;
}

bool Leaderboard::isInLeaderboard(string username) {
    return findPlayer(username) != -1;
}

// ==================== CORE OPERATIONS ====================

void Leaderboard::addScore(string username, int score) {
    int pos = findPlayer(username);
    
    if (pos != -1) {
        if (score > heap[pos].score) {
            heap[pos].score = score;
            heapifyUp(pos);
            heapifyDown(pos);
        }
    }
    else {
        if (size < MAX_TOP) {
            size++;
            heap[size] = LBEntry(username, score);
            heapifyUp(size);
        }
        else if (score > heap[1].score) {
            replaceMin(username, score);
            return; // already saved inside replaceMin
        }
        // If score <= minimum and heap full, ignore
    }

    // Save leaderboard to file after any add/update
    saveToFile();
}

void Leaderboard::updatePlayerScore(string username, int newScore) {
    addScore(username, newScore);
}

// ==================== DISPLAY OPERATIONS ====================

void Leaderboard::printLeaderboard() {
    if (isEmpty()) {
        cout << "\n╔════════════════════════════════════╗" << endl;
        cout << "║         LEADERBOARD EMPTY          ║" << endl;
        cout << "╚════════════════════════════════════╝" << endl;
        return;
    }
    
    displaySorted();
}

void Leaderboard::displaySorted() {
    LBEntry temp[MAX_TOP];
    for (int i = 0; i < size; i++) {
        temp[i] = heap[i + 1];
    }
    
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (temp[j].score > temp[i].score) swap(temp[i], temp[j]);
        }
    }
    
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║              🏆 TOP 10 LEADERBOARD 🏆              ║" << endl;
    cout << "╠════════════════════════════════════════════════════╣" << endl;
    cout << "║  Rank  │      Username      │       Score         ║" << endl;
    cout << "╠════════════════════════════════════════════════════╣" << endl;
    
    for (int i = 0; i < size; i++) {
        cout << "║  ";
        cout << setw(4) << left << (i + 1);
        cout << "  │  ";
        cout << setw(17) << left << temp[i].username;
        cout << " │  ";
        cout << setw(18) << right << temp[i].score;
        cout << "  ║" << endl;
    }
    
    cout << "╚════════════════════════════════════════════════════╝" << endl;
}

// ==================== FILE OPERATIONS ====================

void Leaderboard::loadFromFile() {
    ifstream file("leaderboard.txt");
    
    if (!file.is_open()) return; // empty leaderboard if file missing
    
    string username;
    int score;
    
    while (file >> username >> score) {
        addScore(username, score);
    }
    
    file.close();
}

void Leaderboard::saveToFile() {
    ofstream file("leaderboard.txt");
    
    if (!file.is_open()) {
        cerr << "Error: Could not save leaderboard to file!" << endl;
        return;
    }
    
    for (int i = 1; i <= size; i++) {
        file << heap[i].username << " " << heap[i].score << endl;
    }
    
    file.close();
}



std::vector<LBEntry> Leaderboard::getTopSorted() {
    std::vector<LBEntry> out;
    out.reserve(size);
    for (int i = 1; i <= size; ++i) out.push_back(heap[i]);
    // sort desc by score
    std::sort(out.begin(), out.end(), [](const LBEntry& a, const LBEntry& b){
        return a.score > b.score;
    });
    return out;
}