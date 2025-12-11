#ifndef FRIENDSYSTEM_H
#define FRIENDSYSTEM_H

#include <string>
using namespace std;

// ----------------------------
// Linked list for friend names
// ----------------------------
struct FriendNode {
    string name;
    FriendNode* next;
    FriendNode(string n) : name(n), next(nullptr) {}
};

// ----------------------------
// Hash table entry
// ----------------------------
struct HashEntry {
    string username;
    int used;   // 0 = empty, 1 = filled
    HashEntry() : username(""), used(0) {}
};

class FriendSystem {
private:
    static const int TABLE_SIZE = 101;
    HashEntry table[TABLE_SIZE];

    int hashFunction(const string& key);

public:
    FriendSystem();

    // ----------------------------
    // Hash Table Functions
    // ----------------------------
    void insertUserToHash(const string& username);
    bool userExists(const string& username);

    // ----------------------------
    // Friends List
    // ----------------------------
    void loadFriends(const string& username, FriendNode*& head);
    void saveFriends(const string& username, FriendNode* head);
    bool addFriend(const string& userA, const string& userB);
    void showFriends(const string& username);

    // ----------------------------
    // Friend Requests
    // ----------------------------
    bool sendFriendRequest(const string& from, const string& to);
    void showPendingRequests(const string& username);
    bool acceptFriendRequest(const string& username, const string& requester);
    bool rejectFriendRequest(const string& username, const string& requester);

    // ----------------------------
    // Bonus feature
    // ----------------------------
    void showMutualFriends(const string& A, const string& B);
};

#endif
