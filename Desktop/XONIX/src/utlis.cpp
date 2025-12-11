#include "utiles.h"
#include <fstream>
#include <cstring>
#include <iostream>

using namespace std;

// ------------------------------------------------------
//  LOAD POWER-UP COUNT FOR A USER
//  File format: username powerCount
// ------------------------------------------------------
int loadPowerupInventory(const char* username)
{
    ifstream fin("data/powerups.txt");
    if (!fin) return 0;

    char user[100];
    int count;

    while (fin >> user >> count)
    {
        if (strcmp(user, username) == 0)
        {
            fin.close();
            return count;
        }
    }

    fin.close();
    return 0; // user not found, default 0 power-ups
}

int findUserIndex(const char* username)
{
    ifstream fin("data/users.txt");
    if (!fin) return 1; // default index = 1

    char user[100];
    int index = 1;

    while (fin >> user)
    {
        if (strcmp(user, username) == 0)
        {
            fin.close();
            return index;
        }
        index++;
    }

    fin.close();
    return 1; // fallback index
}
