#include <iostream>
#include <memory>
#include <string>
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

int sayiOku(const std::string& soru) {
    int sayi = 0;
    std::cout << soru;
    while (!(std::cin >> sayi)) {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Lütfen bir sayı girin: ";
    }
    std::cin.ignore(10000, '\n');
    return sayi;
}

int aralikOku(const std::string& soru, int enAz, int enCok) {
    int sayi = sayiOku(soru);
    while (std::cin && (sayi < enAz || sayi > enCok)) {
        std::cout << enAz << " ile " << enCok << " arasında olmalı.\n";
        sayi = sayiOku(soru);
    }
    return sayi;
}

std::string metinOku(const std::string& soru) {
    std::string metin;
    std::cout << soru;
    std::getline(std::cin, metin);
    return metin;
}

void sonucYaz(bool oldu, const std::string& hata) {
    std::cout << (oldu ? "Tamam.\n" : hata + "\n");
}

void notGirMenusu(okul::NotDefteri& defter) {
    std::string no = metinOku("Öğrenci no: ");
    std::string kod = metinOku("Ders kodu: ");
    if (defter.kayitBul(no, kod) == nullptr) {
        std::cout << "Öğrenci bu derse kayıtlı değil.\n";
        return;
    }
    int tur = aralikOku("Tür (1 Sınav, 2 Ödev, 3 Proje): ", 1, 3);
    std::string ad = metinOku("Adı: ");
    int agirlik = aralikOku("Ağırlık (%): ", 1, 100);

    std::unique_ptr<okul::Degerlendirme> d;
    if (tur == 1) {
        int ham = aralikOku("Puan: ", 0, 100);
        d = std::make_unique<okul::Sinav>(ad, agirlik, ham);
    } else if (tur == 2) {
        int ham = aralikOku("Puan: ", 0, 100);
        int gun = aralikOku("Kaç gün gecikti: ", 0, 365);
        d = std::make_unique<okul::Odev>(ad, agirlik, ham, gun);
    } else {
        int rapor = aralikOku("Rapor puanı: ", 0, 100);
        int sunum = aralikOku("Sunum puanı: ", 0, 100);
        d = std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
    }
    sonucYaz(defter.notGir(no, kod, std::move(d)),
             "Eklenemedi: ağırlık toplamı 100'ü geçiyor.");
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
                  << "1) Öğrenci ekle   2) Ders tanımla   3) Derse kaydet\n"
                  << "4) Not gir        5) Karne göster   6) Ders raporu\n"
                  << "7) Örnek veri     8) Öğrenciler     0) Çıkış\n";
        secim = sayiOku("Seçiminiz: ");

        if (secim == 1) {
            std::string no = metinOku("Numara (9 hane): ");
            std::string ad = metinOku("Ad: ");
            std::string soyad = metinOku("Soyad: ");
            sonucYaz(defter.ogrenciEkle(okul::Ogrenci(no, ad, soyad)),
                     "Eklenemedi: bilgiler geçersiz ya da numara zaten var.");
        } else if (secim == 2) {
            std::string kod = metinOku("Ders kodu: ");
            std::string ad = metinOku("Ders adı: ");
            int kredi = aralikOku("Kredi: ", 1, 30);
            sonucYaz(defter.dersEkle(kod, ad, kredi),
                     "Eklenemedi: bilgiler eksik ya da kod zaten var.");
        } else if (secim == 3) {
            std::string no = metinOku("Öğrenci no: ");
            std::string kod = metinOku("Ders kodu: ");
            sonucYaz(defter.derseKaydet(no, kod),
                     "Kaydedilemedi: öğrenci ya da ders yok, ya da zaten kayıtlı.");
        } else if (secim == 4) {
            notGirMenusu(defter);
        } else if (secim == 5) {
            if (!defter.karneYazdir(std::cout, metinOku("Öğrenci no: "))) {
                std::cout << "Öğrenci bulunamadı.\n";
            }
        } else if (secim == 6) {
            if (!defter.dersRaporu(std::cout, metinOku("Ders kodu: "))) {
                std::cout << "Ders bulunamadı.\n";
            }
        } else if (secim == 7) {
            defter.ornekVeriEkle();
            std::cout << "Örnek veri yüklendi.\n";
        } else if (secim == 8) {
            for (const auto& o : defter.ogrenciler()) {
                std::cout << o << '\n';
            }
        } else if (secim != 0) {
            std::cout << "Böyle bir seçenek yok.\n";
        }
    }
}