#ifndef THEMES_H
#define THEMES_H

#include "../include/ThemeNode.h"
#include <string>
using namespace std;



class Themes {
private:
    ThemeNode* root;

    int height(ThemeNode* n) const;
    int balance(ThemeNode* n) const;

    ThemeNode* rotateLeft(ThemeNode* x);
    ThemeNode* rotateRight(ThemeNode* y);
   

    ThemeNode* insertNode(ThemeNode* node, int id, const string& name, const string& desc);
    ThemeNode* searchNode(ThemeNode* node, int id) const;

    void inorder(ThemeNode* node, void (*visit)(ThemeNode*));
    void deleteAll(ThemeNode* node);

public:
    Themes();
    ~Themes();
    ThemeNode* getRoot() const { return root; }
    void insertTheme(int id, const string& name, const string& desc);
    ThemeNode* searchTheme(int id) const;
 
void inorder(ThemeNode* node, void (*visit)(ThemeNode*)) const;
void listThemes(void (*visit)(ThemeNode*)) const;

    bool loadFromFile(const string& filename);
    bool saveToFile(const string& filename) const;
};



#endif