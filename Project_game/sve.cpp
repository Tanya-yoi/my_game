#include <iostream>
#include "h.h"
using namespace std;

int win=0; //для определения победы
int xod=0;//счетчик ходов
int a;//рамер поля
vector<vector<int>> vec;

int main() {
    setlocale(LC_ALL, "RU");
    bool exitg = false; // Флаг для выхода из всей игры

    while (!exitg) {

        instruction();
        cout << "|----------------------------------------------|" << endl;
        cout << "|            ИГРА 'ГАСИМ СВЕТ'                 |" << endl;
        cout << "|----------------------------------------------|" << endl;
        cout << "Введите размер игрового поля (n>1): ";
        cin >> a;
        
        while (a <= 1 || cin.fail()) {
            cout << "недопустимый размер игрового поля!" << endl;
            cout << "попробуйте снова: ";
            cin >> a;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Игнорировать неверный ввод
        }
        
        arr2d(a);
        xod = 0;
        


        bool restartg = false; // Флаг для перезапуска игры

        do {
            cout << "\n------------------------------------" << endl;
            cout << "1. Сделать ход" << endl;
            cout << "2. Загрузить сохранение" << endl;
            cout << "3. Сохранить игру" << endl;
            cout << "4. Новая игра" << endl;
            cout << "0. Выход из игры" << endl;
            cout << "--------------------------------------" << endl;
            cout << "Ход: " << xod << " | Поле: " << a << "x" << a << endl;
            cout << "Выбор: ";

            int d;
            cin >> d;

            switch (d) {
            case 1: {
                int x, y;
                cout << "Введите координаты (строка столбец): ";
                cin >> x >> y;

                if (x < 0 || x >= a || y < 0 || y >= a) {
                    cout << "Ошибка: координаты вне диапазона!" << endl;
                    break;
                }

                vec[x][y] = !vec[x][y];

                xod++;

                if (x > 0) {
                    vec[x - 1][y] = !vec[x - 1][y];
                }
                if (x < a - 1) {
                    vec[x + 1][y] = !vec[x + 1][y];
                }
                if (y > 0) {
                    vec[x][y - 1] = !vec[x][y - 1];
                }
                if (y < a - 1) {
                    vec[x][y + 1] = !vec[x][y + 1];
                }

                disp(a);

                if (win == 0) {
                    cout << "\n ПОБЕДА! " << endl;
                    cout << "Ходов: " << xod << endl;

                    cout << "\n1. Новая игра" << endl;
                    cout << "2. Загрузить сохранение" << endl;
                    cout << "0. Выход" << endl;
                    cout << "Выбор: ";

                    int choice;
                    cin >> choice;

                    if (choice == 1) {
                        restartg = true;
                    }
                    else if (choice == 2) {
                        if (loadg("game.txt")) {
                            disp(a);
                        }
                    }
                    else if (choice == 0) {
                        exitg = true;
                        restartg = true;
                    }
                }

                break;
            }

            case 2:
                if (loadg("game.txt")) {
                    disp(a);
                }
                break;

            case 3:
                saveg(a, xod);
                break;

            case 4:
                restartg = true;
                break;

            case 0:
                exitg = true;
                restartg = true;
                break;

            default:
                cout << "Неверный выбор!" << endl;
            }

        } while (!restartg && !exitg);
    }

    cout << "Выход из игры" << endl;
    return 0;
}