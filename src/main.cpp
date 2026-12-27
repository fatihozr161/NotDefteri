#include <iostream>
#include "ogrenci.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    okul::Ogrenci a("202612345", "Ayşe", "Yılmaz");
    okul::Ogrenci b("202612346", "Mehmet", "Kaya");
    std::cout << a << '\n';
    std::cout << (a == b) << '\n';
    std::cout << (a < b) << '\n';
}