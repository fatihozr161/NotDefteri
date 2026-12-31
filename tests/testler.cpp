#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include "harf_notu.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

using namespace okul;

bool yakin(double a, double b) {
    return std::abs(a - b) < 0.001;
}

void testOgrenci() {
    assert(Ogrenci("202612345", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("12", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("12345678a", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("202612345", "", "Yılmaz").gecerliMi());

    Ogrenci a("202612345", "Ayşe", "Yılmaz");
    Ogrenci b("202612345", "Ali", "Can");
    Ogrenci c("202612346", "Mehmet", "Kaya");
    assert(a == b);
    assert(a < c);

    std::ostringstream os;
    os << a;
    assert(os.str() == "Ayşe Yılmaz (202612345)");
}

void testDegerlendirme() {
    assert(yakin(Sinav("Ara", 40, 78).puan(), 78));
    assert(yakin(Odev("Lab", 20, 90, 1).puan(), 80));
    assert(yakin(Odev("Lab", 20, 60, 7).puan(), 0));
    assert(yakin(Proje("Proje", 40, 85, 90).puan(), 88));
}

void testDersKaydi() {
    auto ders = std::make_shared<const DersTanimi>(DersTanimi{"BILB2001", "YG I", 5});
    DersKaydi k(ders);
    assert(yakin(k.ortalama(), 0));
    assert(!k.agirlikTamMi());

    k += std::make_unique<Sinav>("Ara", 40, 78);
    k += std::make_unique<Odev>("Lab", 20, 90, 1);
    k += std::make_unique<Proje>("Proje", 40, 85, 90);
    assert(yakin(k.ortalama(), 82.4));
    assert(k.agirlikTamMi());
}

void testHarfNotu() {
    assert(harfNotu(82.4) == "BB");
    assert(harfNotu(49.9) == "FF");
    assert(harfNotu(50) == "FD");
    assert(harfNotu(89.99999999) == "AA");
    assert(harfNotu(89.98) == "BA");
    assert(yakin(katsayi("BB"), 3.0));
    assert(yakin(katsayi("FF"), 0));
}

void testListe() {
    Liste<int> bos;
    assert(bos.bosMu());
    int sayac = 0;
    for (int x : bos) sayac += x + 1;
    assert(sayac == 0);

    Liste<int> liste;
    liste.ekleSona(1);
    assert(liste.boyut() == 1);
    liste.ekleSona(2);
    liste.ekleSona(3);

    std::string sira;
    const Liste<int>& okunur = liste;
    for (const auto& x : okunur) sira += std::to_string(x);
    assert(sira == "123");

    for (auto& x : liste) x *= 10;
    assert(*liste.begin() == 10);
}

void testNotDefteri() {
    NotDefteri d;
    assert(!d.ogrenciEkle(Ogrenci("12", "Ali", "Can")));
    assert(d.ogrenciEkle(Ogrenci("202600001", "Ali", "Can")));
    assert(!d.ogrenciEkle(Ogrenci("202600001", "Veli", "Can")));
    assert(d.ogrenciler().boyut() == 1);

    assert(d.dersEkle("MAT1001", "Matematik I", 4));
    assert(!d.dersEkle("MAT1001", "Matematik I", 4));
    assert(!d.derseKaydet("202600001", "YOK"));
    assert(d.derseKaydet("202600001", "MAT1001"));
    assert(!d.derseKaydet("202600001", "MAT1001"));

    assert(d.notGir("202600001", "MAT1001", std::make_unique<Sinav>("Ara", 60, 50)));
    assert(!d.notGir("202600001", "MAT1001", std::make_unique<Sinav>("Final", 50, 50)));
}

void testKarne() {
    NotDefteri d;
    d.ornekVeriEkle();
    std::ostringstream os;
    assert(d.karneYazdir(os, "202612345"));
    assert(os.str().find("Ortalama: 82.4  Harf: BB") != std::string::npos);
    assert(os.str().find("GANO: 3.00") != std::string::npos);
    assert(!d.karneYazdir(os, "999999999"));

    Karne bos;
    assert(yakin(bos.gano(), 0));
}

int main() {
    testOgrenci();
    testDegerlendirme();
    testDersKaydi();
    testHarfNotu();
    testListe();
    testNotDefteri();
    testKarne();
    std::cout << "Tüm testler geçti\n";
}