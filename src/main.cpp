#include <iostream>
#include <memory>
#include <vector>
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    std::vector<std::unique_ptr<okul::Degerlendirme>> notlar;
    notlar.push_back(std::make_unique<okul::Sinav>("Ara Sınav", 40, 78));
    notlar.push_back(std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1));
    notlar.push_back(std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90));

    for (const auto& n : notlar) {
        std::cout << n->tur() << " - " << n->ad() << ": " << n->puan() << '\n';
    }
}