#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

#include "radio.hpp"

std::ofstream out;

void Print(const std::string& s) {
    std::cout << s << "\n";
    out << s << "\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    out.open("output.txt");
    std::ifstream st("stations.txt"), sel("select.txt");
    if (!st || !sel) {
        Print("Не вдалося відкрити вхідні файли");
        return 1;
    }

    Radio radio;
    std::string name;
    double f;
    while (st >> name >> f) radio.AddStation(name, f);
    radio.TurnOn();
    Print("=== Тестування виключень класу Radio ===");
    Print("Стан: " + radio.State());

    while (sel >> name) {
        Print("> Вибір станції " + name);
        try {
            radio.SelectStation(name);
            Print("  OK: " + radio.State());
        } catch (const StationNotFoundException& e) {
            Print(std::string("  Виключення StationNotFoundException: ") + e.what());
            Print("  Стан приймача не змінено: " + radio.State());
        } catch (const RadioException& e) {
            Print(std::string("  Інше виключення радіоприймача: ") + e.what());
        }
    }

    try {
        radio.SelectStation("Radio_404");
    } catch (const std::exception& e) {
        Print(std::string("Перехоплено як std::exception: ") + e.what());
    }
    Print("Програма завершилась коректно. Результати записано у файл output.txt");
    return 0;
}
