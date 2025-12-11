#include "../include/Themes.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include<functional>

Themes::Themes() : root(nullptr) {}
Themes::~Themes() { deleteAll(root); }

int Themes::height(ThemeNode* n) const { return n ? n->height : 0; }
int Themes::balance(ThemeNode* n) const { return n ? height(n->left) - height(n->right) : 0; }

ThemeNode* Themes::rotateRight(ThemeNode* y) {
    ThemeNode* x = y->left;
    ThemeNode* T2 = x->right;
    x->right = y;
    y->left = T2;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));
    return x;
}

ThemeNode* Themes::rotateLeft(ThemeNode* x) {
    ThemeNode* y = x->right;
    ThemeNode* T2 = y->left;
    y->left = x;
    x->right = T2;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}

ThemeNode* Themes::insertNode(ThemeNode* node, int id, const string& name, const string& desc) {
    if (!node) return new ThemeNode(id, name, desc);
    if (id < node->id) node->left = insertNode(node->left, id, name, desc);
    else if (id > node->id) node->right = insertNode(node->right, id, name, desc);
    else return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int bf = balance(node);

    if (bf > 1 && id < node->left->id) return rotateRight(node);
    if (bf < -1 && id > node->right->id) return rotateLeft(node);
    if (bf > 1 && id > node->left->id) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bf < -1 && id < node->right->id) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

ThemeNode* Themes::searchNode(ThemeNode* node, int id) const {
    if (!node) return nullptr;
    if (id == node->id) return node;
    if (id < node->id) return searchNode(node->left, id);
    return searchNode(node->right, id);
}

void Themes::inorder(ThemeNode* node, void (*visit)(ThemeNode*)) {
    if (!node) return;
    inorder(node->left, visit);
    visit(node);
    inorder(node->right, visit);
}

void Themes::deleteAll(ThemeNode* node) {
    if (!node) return;
    deleteAll(node->left);
    deleteAll(node->right);
    delete node;
}

void Themes::insertTheme(int id, const string& name, const string& desc) {
    root = insertNode(root, id, name, desc);
}

ThemeNode* Themes::searchTheme(int id) const {
    return searchNode(root, id);
}
void Themes::inorder(ThemeNode* node, void (*visit)(ThemeNode*)) const {
    if (!node) return;
    inorder(node->left, visit);
    visit(node);
    inorder(node->right, visit);
}
void Themes::listThemes(void (*visit)(ThemeNode*)) const {
    inorder(root, visit);
}


bool Themes::loadFromFile(const string& filename) {
    ifstream fin(filename.c_str());
    if (!fin.good()) return false;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);

        string idstr, name, desc;
        getline(ss, idstr, ',');
        getline(ss, name, ',');
        getline(ss, desc);

        int id = atoi(idstr.c_str());
        insertTheme(id, name, desc);
    }

    fin.close();
    return true;
}

bool Themes::saveToFile(const string& filename) const {
    ofstream fout(filename.c_str());
    if (!fout.good()) return false;

    function<void(ThemeNode*)> writeNode = [&](ThemeNode* n) {
        if (!n) return;
        writeNode(n->left);
        fout << n->id << "," << n->name << "," << n->desc << "\n";
        writeNode(n->right);
    };

    writeNode(root);
    fout.close();
    return true;
}
