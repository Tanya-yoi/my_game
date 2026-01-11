#pragma once

#include <string>
#include <vector>
using namespace std;

void instruction();


extern vector<vector<int>> vec;
extern int win;
extern int xod;
extern int a;

bool saveg(int size, int moves);
void disp(int x);
void arr2d(int n);
bool loadg(const string& filename);
