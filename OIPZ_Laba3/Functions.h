#pragma once
#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <limits>
#include <cmath>
using std::invalid_argument;
using std::runtime_error;

inline void validateInput(double a, double b, double h, int n) {
    if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(h)) {
        throw invalid_argument("Values must be finite");
    }

    if (a > b) {
        throw invalid_argument("a must be <= b");
    }

    if (h <= 0) {
        throw invalid_argument("h must be positive");
    }

    if (n < 1) {
        throw invalid_argument("n must be >= 1");
    }
}


inline double calculateY(double x, int n) {
    if (!std::isfinite(x) || n < 1) {
        throw invalid_argument("Invalid arguments");
    }

    double y = 0.0;

    if (x < 0) {
        for (int i = 1; i <= n - 1; i++) {
            for (int j = 1; j <= n; j++) {
                y += x - i * i + j;
            }
        }
    }
    else {
        for (int i = 0; i <= n - 1; i++) {
            y += (x - 1.0) / (i + 1.0);
        }
    }

    return y;
}

// НОВИЙ КОД УСПАДКОВАНОЇ ПРОГРАМИ
struct IntervalStats {
    double minVal;
    double maxVal;
    double avgVal;
    int count;
};

// Зчитування a, b, h, n з текстового файлу 
inline void readParametersFromFile(const std::string& filename, double& a, double& b, double& h, int& n) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        throw runtime_error("Помилка: не вдалося відкрити вхідний файл '" + filename + "'.");
    }
    if (!(inFile >> a >> b >> h >> n)) {
        throw invalid_argument("Помилка: некоректний формат або недостатньо даних у файлі '" + filename + "'.");
    }
    inFile.close();
}

// Розрахунок статистики (min, max, середнє) на інтервалі [a; b] 
inline IntervalStats calculateIntervalStats(double a, double b, double h, int n) {
    validateInput(a, b, h, n);

    double minY = (std::numeric_limits<double>::max)();
    double maxY = std::numeric_limits<double>::lowest();
    double sumY = 0.0;
    int pointsCount = 0;

    for (double x = a; x <= b + 1e-9; x += h) {
        double y = calculateY(x, n);
        if (y < minY) minY = y;
        if (y > maxY) maxY = y;
        sumY += y;
        pointsCount++;
    }

    IntervalStats stats{};
    stats.minVal = minY;
    stats.maxVal = maxY;
    stats.count = pointsCount;
    stats.avgVal = (pointsCount > 0) ? (sumY / pointsCount) : 0.0;
    return stats;
}

inline void processAndOutput(double a, double b, double h, int n, bool saveToFile, const std::string& outFilename = "results.txt") {
    std::ofstream outFile;
    if (saveToFile) {
        outFile.open(outFilename);
        if (!outFile.is_open()) {
            throw runtime_error("Помилка: не вдалося відкрити файл '" + outFilename + "' для запису.");
        }
    }

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\nРезультати обчислень:\n";
    std::cout << "-------------------------\n";
    std::cout << std::setw(10) << "x" << " | " << std::setw(12) << "y" << "\n";
    std::cout << "-------------------------\n";

    if (saveToFile) {
        outFile << std::fixed << std::setprecision(4);
        outFile << "Результати обчислень:\n";
        outFile << "-------------------------\n";
        outFile << std::setw(10) << "x" << " | " << std::setw(12) << "y" << "\n";
        outFile << "-------------------------\n";
    }

    for (double x = a; x <= b + 1e-9; x += h) {
        double y = calculateY(x, n);
        std::cout << std::setw(10) << x << " | " << std::setw(12) << y << "\n";
        if (saveToFile) {
            outFile << std::setw(10) << x << " | " << std::setw(12) << y << "\n";
        }
    }

 
    IntervalStats stats = calculateIntervalStats(a, b, h, n);

    std::cout << "-------------------------\n";
    std::cout << "Статистика по інтервалу (" << stats.count << " точок):\n";
    std::cout << "Мінімальне значення (y_min):  " << stats.minVal << "\n";
    std::cout << "Максимальне значення (y_max): " << stats.maxVal << "\n";
    std::cout << "Середнє значення (y_avg):     " << stats.avgVal << "\n";

    if (saveToFile) {
        outFile << "-------------------------\n";
        outFile << "Статистика по інтервалу (" << stats.count << " точок):\n";
        outFile << "Мінімальне значення (y_min):  " << stats.minVal << "\n";
        outFile << "Максимальне значення (y_max): " << stats.maxVal << "\n";
        outFile << "Середнє значення (y_avg):     " << stats.avgVal << "\n";
        outFile.close();
        std::cout << "\nРезультати та статистику збережено у файл '" << outFilename << "'.\n";
    }
}
