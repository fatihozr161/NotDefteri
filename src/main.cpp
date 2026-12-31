#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

std::string metinOku(const std::string& soru) {
    std::string metin;
    std::cout << soru;
    std::getline(std::cin, metin);
    return metin;
}

template<typename T>
T sayiOku(const std::string& soru) {
    while (true) {
        std::string satir = metinOku(soru);
        if (!std::cin) return T{};
        for (char& c : satir) {
            if (c == ',') c = '.';
        }
        std::istringstream akis(satir);
        T sayi{};
        std::string kalan;
        if (akis >> sayi && !(akis >> kalan)) return sayi;
        std::cout << "Lütfen bir sayı girin.\n";
    }
}

int aralikOku(const std::string& soru, int enAz, int enCok) {
    int sayi = sayiOku<int>(soru);
    while (std::cin && (sayi < enAz || sayi > enCok)) {
        std::cout << enAz << " ile " << enCok << " arasında olmalı.\n";
        sayi = sayiOku<int>(soru);
    }
    return sayi;
}

void notGirMenusu(okul::NotDefteri& defter) {
    std::string no = metinOku("Öğrenci no: ");
    std::string kod = metinOku("Ders kodu: ");
    defter.kayitBul(no, kod);

    int tur = aralikOku("Tür (1 Sınav, 2 Ödev, 3 Proje): ", 1, 3);
    std::string ad = metinOku("Adı: ");
    double agirlik = sayiOku<double>("Ağırlık (%): ");

    std::unique_ptr<okul::Degerlendirme> d;
    if (tur == 1) {
        double ham = sayiOku<double>("Puan: ");
        d = std::make_unique<okul::Sinav>(ad, agirlik, ham);
    } else if (tur == 2) {
        double ham = sayiOku<double>("Puan: ");
        int gun = aralikOku("Kaç gün gecikti: ", 0, 365);
        d = std::make_unique<okul::Odev>(ad, agirlik, ham, gun);
    } else {
        double rapor = sayiOku<double>("Rapor puanı: ");
        double sunum = sayiOku<double>("Sunum puanı: ");
        d = std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
    }
    defter.notGir(no, kod, std::move(d));
    std::cout << "Not eklendi.\n";
}

void secimiUygula(okul::NotDefteri& defter, int secim) {
    if (secim == 1) {
        std::string no = metinOku("Numara (9 hane): ");
        std::string ad = metinOku("Ad: ");
        std::string soyad = metinOku("Soyad: ");
        defter.ogrenciEkle(okul::Ogrenci(no, ad, soyad));
        std::cout << "Öğrenci eklendi.\n";
    } else if (secim == 2) {
        std::string kod = metinOku("Ders kodu: ");
        std::string ad = metinOku("Ders adı: ");
        int kredi = aralikOku("Kredi: ", 1, 30);
        defter.dersEkle(kod, ad, kredi);
        std::cout << "Ders tanımlandı.\n";
    } else if (secim == 3) {
        std::string no = metinOku("Öğrenci no: ");
        std::string kod = metinOku("Ders kodu: ");
        defter.derseKaydet(no, kod);
        std::cout << "Derse kaydedildi.\n";
    } else if (secim == 4) {
        notGirMenusu(defter);
    } else if (secim == 5) {
        defter.karneYazdir(std::cout, metinOku("Öğrenci no: "));
    } else if (secim == 6) {
        defter.dersRaporu(std::cout, metinOku("Ders kodu: "));
    } else if (secim == 7) {
        defter.ornekVeriEkle();
        std::cout << "Örnek veri yüklendi.\n";
    } else if (secim == 8) {
        for (const auto& o : defter.ogrenciler()) {
            std::cout << o << '\n';
        }
    } else if (secim == 9) {
        defter.alfabetikListe(std::cout);
    } else if (secim == 10) {
        defter.onurListesi(std::cout, aralikOku("Kaç kişi: ", 1, 100));
    } else if (secim != 0) {
        std::cout << "Böyle bir seçenek yok.\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    okul::NotDefteri defter;
    int secim = -1;
    while (secim != 0) {
        std::cout << "\n====== NotDefteri ======\n"
                  << "1) Öğrenci ekle    2) Ders tanımla    3) Derse kaydet\n"
                  << "4) Not gir         5) Karne göster    6) Ders raporu\n"
                  << "7) Örnek veri      8) Öğrenciler      9) Alfabetik liste\n"
                  << "10) Onur listesi   0) Çıkış\n";
        secim = sayiOku<int>("Seçiminiz: ");
        try {
            secimiUygula(defter, secim);
        } catch (const okul::NotDefteriHatasi& hata) {
            std::cout << "HATA: " << hata.what() << '\n';
        }
    }
}