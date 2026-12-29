#include <iostream>
#include <memory>
#include "harf_notu.hpp"
#include "karne.hpp"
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

    auto ders = std::make_shared<okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});

    okul::Karne karne;
    okul::DersKaydi& kayit = karne.dersEkle(ders);
    kayit += std::make_unique<okul::Sinav>("Ara Sınav", 40, 78);
    kayit += std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1);
    kayit += std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90);

    std::cout << "Ortalama: " << kayit.ortalama() << '\n';
    std::cout << "Harf: " << okul::harfNotu(kayit.ortalama()) << '\n';
    std::cout << "GANO: " << karne.gano() << '\n';
}