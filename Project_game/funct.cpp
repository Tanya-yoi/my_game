#include <iostream>
#include <vector>
#include <random>
#include <ctime>
#include <cstdlib>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>
#include "h.h"
using namespace std;


void instruction() {
    setlocale(LC_ALL, "RU");
    cout << "Добро пожаловать в игру 'гасим свет'! " << endl;
    cout << "Поле размером nxn заполнено 0 и 1, где 0 - клетка выключена и 1 - включена." << endl;
    cout << "Цель игры сделать так, чтобы все клетки на поле были выключены. " << endl;
    cout << "При нажатии на любую клетку смежные с ней(сверху,снизу,справа,слева) меняются либо на 0, либо на 1. " << endl;
}



bool saveg(int size, int moves) {
    ofstream file("game.txt");
    if (!file) return false;

    file << size << endl;
    file << moves << endl;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            file << vec[i][j] << " ";
        }
        file << endl;
    }

    file.close();
    cout << "Игра сохранена в game.txt" << endl;
    return true;
}



void disp(int x) {

    cout << "   ";
    for (int j = 0; j < x; j++) {
        cout << "" << setw(2) << j << " ";
    }
    cout << endl;


    cout << "   ";
    for (int j = 0; j < x; j++) {
        cout << "----";
    }
    cout << endl;
    win = 0;

    for (int i = 0; i < x; i++) {
        cout << setw(2) << i << " ";
        for (int j = 0; j < x; j++) {
            cout << "|" << vec[i][j] << "|";
            win = win + vec[i][j];
        }
        cout << endl;
    }
}

void arr2d(int n) {
    srand(static_cast<unsigned int>(time(0)));
    vec.resize(n);
    for (int i = 0; i < n; ++i) {
        vec[i].resize(n);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int randomNumber = rand();
            int die = (randomNumber % 2);
            vec[i][j] = die;
        }
    }




    disp(n);
}

bool loadg(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << " Ошибка: файл сохранения не найден!" << endl;
        return false;
    }


    if (!(file >> a)) {
        cout << " Ошибка: неверный формат файла!" << endl;
        return false;
    }


    if (!(file >> xod)) {
        cout << " Ошибка: неверный формат файла!" << endl;
        return false;
    }


    vec.clear();
    vec.resize(a, vector<int>(a));


    for (int i = 0; i < a; i++) {
        for (int j = 0; j < a; j++) {
            if (!(file >> vec[i][j])) {
                cout << " Ошибка: неверный формат файла!" << endl;
                return false;
            }
        }
    }

    file.close();
    cout << " Игра успешно загружена из файла: " << filename << endl;
    cout << "Размер поля: " << a << "x" << a << endl;
    cout << "Ходов сделано: " << xod << endl;
    return true;
}