#define NOMINMAX
#include <windows.h>
#include "Functions.h"
#include <iostream>
#include <stdexcept>

using namespace std;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, ".UTF8");

    double a = 0.0, b = 0.0, h = 0.0;
    int n = 0;

    try {
        // НОВИЙ КОД: СПОЧАТКУ ПИТАЄМО ЯК ЗЧИТУВАТИ ДАНІ
        int inputChoice = 0;
        cout << "Оберіть джерело вхідних даних (1 - з клавіатури, 2 - з файлу input.txt): ";
        if (!(cin >> inputChoice) || (inputChoice != 1 && inputChoice != 2)) {
            throw invalid_argument("Помилка: некоректний вибір джерела даних (очікується 1 або 2).");
        }

        if (inputChoice == 1) {
            cout << "Введіть a: ";
            if (!(cin >> a)) {
                throw invalid_argument("Помилка: некоректне значення a.");
            }

            cout << "Введіть b: ";
            if (!(cin >> b)) {
                throw invalid_argument("Помилка: некоректне значення b.");
            }

            cout << "Введіть крок h: ";
            if (!(cin >> h)) {
                throw invalid_argument("Помилка: некоректне значення кроку h.");
            }

            cout << "Введіть n: ";
            if (!(cin >> n)) {
                throw invalid_argument("Помилка: некоректне значення n.");
            }
        }
        else {
            //Считывание параметров из файла input.txt
            readParametersFromFile("input.txt", a, b, h, n);
            cout << "Зчитано параметри з файлу: a = " << a << ", b = " << b
                << ", h = " << h << ", n = " << n << "\n";
        }

        // Валідація отриманих параметрів
        validateInput(a, b, h, n);

        int saveChoice = 0;
        cout << "Зберегти результати у файл results.txt? (1 - так, 0 - ні): ";
        if (!(cin >> saveChoice) || (saveChoice != 0 && saveChoice != 1)) {
            throw invalid_argument("Помилка: некоректний вибір режиму збереження (очікується 0 або 1).");
        }

        //розрахунок статистики та виведення результатів
        processAndOutput(a, b, h, n, saveChoice == 1);
    }
    catch (const exception& ex) {
        cerr << "\n[ПОМИЛКА] " << ex.what() << "\n";
        return 1;
    }

    return 0;
}