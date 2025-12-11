#include "../include/Friendsystem.h"
#include <iostream>
#include <fstream>
using namespace std;

// --------------------------------------
// Constructor (initialize hash table)
// --------------------------------------
FriendSystem::FriendSystem() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].used = 0;
        table[i].username = "";
    }
}

// --------------------------------------
// Hash Function
// --------------------------------------
int FriendSystem::hashFunction(const string& key) {
    int sum = 0;
    for (char c : key) sum += c;
    return sum % TABLE_SIZE;
}

// --------------------------------------
// Insert user into hash table
// --------------------------------------
void FriendSystem::insertUserToHash(const string& username) {
    int idx = hashFunction(username);

    while (table[idx].used == 1) {
        idx = (idx + 1) % TABLE_SIZE;
    }

    table[idx].username = username;
    table[idx].used = 1;
}

// --------------------------------------
// Check if user exists using hash table
// --------------------------------------
bool FriendSystem::userExists(const string& username) {
    ifstream file("data/users.txt");
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        size_t p1 = line.find(",");     // after ID
        size_t p2 = line.find(",", p1 + 1); // after username

        if (p1 == string::npos || p2 == string::npos) continue;

        string uname = line.substr(p1 + 1, p2 - p1 - 1); // username is second column

        if (uname == username)
            return true;
    }
    return false;
}


// --------------------------------------
// Load a user's friend list
// --------------------------------------
void FriendSystem::loadFriends(const string& username, FriendNode*& head) {

    ifstream file("data/friends.txt");
    string line;

    head = nullptr;
    FriendNode* tail = nullptr;

    while (getline(file, line)) {
        if (line.rfind(username + ":", 0) == 0) {

            string list = line.substr(username.length() + 1);
            string name = "";

            for (char c : list) {
                if (c == ',' || c == '\n') {
                    if (!name.empty()) {
                        FriendNode* node = new FriendNode(name);
                        if (!head) head = node;
                        else tail->next = node;
                        tail = node;
                        name = "";
                    }
                } else {
                    name += c;
                }
            }

            if (!name.empty()) {
                FriendNode* node = new FriendNode(name);
                if (!head) head = node;
                else tail->next = node;
            }

            return;
        }
    }
}

// --------------------------------------
// Save updated friend list
// --------------------------------------
void FriendSystem::saveFriends(const string& username, FriendNode* head) {

    ifstream file("data/friends.txt");
    ofstream temp("data/temp.txt");

    string line;
    bool found = false;

    while (getline(file, line)) {

        if (line.rfind(username + ":", 0) == 0) {
            found = true;
            temp << username << ":";

            FriendNode* cur = head;
            while (cur) {
                temp << cur->name;
                if (cur->next) temp << ",";
                cur = cur->next;
            }
            temp << "\n";
        }
        else {
            temp << line << "\n";
        }
    }

    if (!found) {
        temp << username << ":";
        FriendNode* cur = head;
        while (cur) {
            temp << cur->name;
            if (cur->next) temp << ",";
            cur = cur->next;
        }
        temp << "\n";
    }

    file.close();
    temp.close();
    remove("data/friends.txt");
    rename("data/temp.txt", "data/friends.txt");
}

// --------------------------------------
// Add friend in both directions
// --------------------------------------
bool FriendSystem::addFriend(const string& userA, const string& userB) {

    if (!userExists(userA) || !userExists(userB)) {
        cout << "User does not exist.\n";
        return false;
    }

    FriendNode* listA = nullptr;
    loadFriends(userA, listA);

    FriendNode* cur = listA;
    while (cur) {
        if (cur->name == userB) {
            cout << "Already friends.\n";
            return false;
        }
        cur = cur->next;
    }

    FriendNode* newNode = new FriendNode(userB);
    newNode->next = listA;
    listA = newNode;
    saveFriends(userA, listA);

    FriendNode* listB = nullptr;
    loadFriends(userB, listB);
    FriendNode* newNode2 = new FriendNode(userA);
    newNode2->next = listB;
    listB = newNode2;
    saveFriends(userB, listB);

    return true;
}

// --------------------------------------
// Show friends
// --------------------------------------
void FriendSystem::showFriends(const string& username) {

    if (!userExists(username)) {
        cout << "User not found.\n";
        return;
    }

    FriendNode* head = nullptr;
    loadFriends(username, head);

    cout << "Friends of " << username << ":\n";

    if (!head) {
        cout << "(No friends)\n";
        return;
    }

    for (FriendNode* cur = head; cur; cur = cur->next)
        cout << " - " << cur->name << "\n";
}

// --------------------------------------
// Send friend request
// --------------------------------------
bool FriendSystem::sendFriendRequest(const string& from, const string& to) {

    if (!userExists(from) || !userExists(to)) return false;

    ifstream in("data/requests.txt");
    ofstream temp("data/temp.txt");

    string line;
    bool found = false;

    while (getline(in, line)) {
        if (line.rfind(to + ":", 0) == 0) {
            found = true;
            temp << line << "," << from << "\n";
        } else {
            temp << line << "\n";
        }
    }

    if (!found) {
        temp << to << ":" << from << "\n";
    }

    in.close();
    temp.close();
    remove("data/requests.txt");
    rename("data/temp.txt","data/requests.txt");
    return true;
}

// --------------------------------------
// Show pending requests
// --------------------------------------
void FriendSystem::showPendingRequests(const string& username) {

    ifstream in("data/requests.txt");
    string line;

    while (getline(in, line)) {
        if (line.rfind(username + ":", 0) == 0) {
            cout << "Pending requests for " << username << ":\n";
            cout << line.substr(username.length() + 1) << "\n";
            return;
        }
    }
    cout << "(No requests)\n";
}

// --------------------------------------
// Accept friend request
// --------------------------------------
bool FriendSystem::acceptFriendRequest(const string& username, const string& requester) {

    addFriend(username, requester);

    ifstream in("data/requests.txt");
    ofstream out("data/temp.txt");
    string line;

    while (getline(in, line)) {
        if (line.rfind(username + ":", 0) == 0) {

            out << username << ":";

            string r = "";
            for (char c : line.substr(username.length() + 1)) {

                if (c == ',' || c == '\n') {
                    if (r != requester) out << r << ",";
                    r = "";
                }
                else r += c;
            }

            if (r != "" && r != requester)
                out << r;

            out << "\n";
        }
        else out << line << "\n";
    }

    in.close();
    out.close();
    remove("data/requests.txt");
    rename("data/temp.txt", "data/requests.txt");

    return true;
}

// --------------------------------------
// Reject friend request
// --------------------------------------
bool FriendSystem::rejectFriendRequest(const string& username, const string& requester) {

    ifstream in("data/requests.txt");
    ofstream out("data/temp.txt");
    string line;

    while (getline(in, line)) {
        if (line.rfind(username + ":", 0) == 0) {

            out << username << ":";

            string name = "";
            for (char c : line.substr(username.length() + 1)) {
                if (c == ',' || c == '\n') {
                    if (name != requester) out << name << ",";
                    name = "";
                }
                else name += c;
            }

            if (name != "" && name != requester)
                out << name;

            out << "\n";
        }
        else out << line << "\n";
    }

    in.close();
    out.close();
    remove("data/requests.txt");
    rename("data/temp.txt", "data/requests.txt");

    return true;
}

// --------------------------------------
// Mutual friends
// --------------------------------------
void FriendSystem::showMutualFriends(const string& A, const string& B) {

    FriendNode* listA = nullptr;
    FriendNode* listB = nullptr;

    loadFriends(A, listA);
    loadFriends(B, listB);

    cout << "Mutual friends:\n";

    for (FriendNode* a = listA; a; a = a->next) {
        for (FriendNode* b = listB; b; b = b->next) {
            if (a->name == b->name)
                cout << " - " << a->name << "\n";
        }
    }
}
