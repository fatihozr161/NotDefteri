#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "agac.hpp"
#include "algoritmalar.hpp"
#include "harf_notu.hpp"
#include "hash_tablosu.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include "soyad_sirasi.hpp"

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

template<typename Hata, typename Islem>
bool firlatirMi(Islem islem) {
    try {
        islem();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

void testNotDefteri() {
    NotDefteri d;
    assert(firlatirMi<KayitHatasi>([&] { d.ogrenciEkle(Ogrenci("12", "Ali", "Can")); }));
    d.ogrenciEkle(Ogrenci("202600001", "Ali", "Can"));
    assert(firlatirMi<KayitHatasi>([&] { d.ogrenciEkle(Ogrenci("202600001", "Veli", "Can")); }));
    assert(d.ogrenciler().boyut() == 1);

    d.dersEkle("MAT1001", "Matematik I", 4);
    assert(firlatirMi<KayitHatasi>([&] { d.dersEkle("MAT1001", "Matematik I", 4); }));
    assert(firlatirMi<DersBulunamadi>([&] { d.derseKaydet("202600001", "YOK"); }));
    assert(firlatirMi<OgrenciBulunamadi>([&] { d.derseKaydet("999999999", "MAT1001"); }));
    d.derseKaydet("202600001", "MAT1001");
    assert(firlatirMi<KayitHatasi>([&] { d.derseKaydet("202600001", "MAT1001"); }));
}

void testHatalar() {
    NotDefteri d;
    d.ogrenciEkle(Ogrenci("202600001", "Ali", "Can"));
    d.dersEkle("MAT1001", "Matematik I", 4);
    d.derseKaydet("202600001", "MAT1001");
    d.notGir("202600001", "MAT1001", std::make_unique<Sinav>("Ara", 60, 50));
    assert(firlatirMi<AgirlikHatasi>([&] {
        d.notGir("202600001", "MAT1001", std::make_unique<Sinav>("Final", 50, 50));
    }));
    assert(yakin(d.kayitBul("202600001", "MAT1001").agirlikToplami(), 60));

    assert(firlatirMi<GecersizNot>([] { Sinav("Ara", 40, 101); }));
    assert(firlatirMi<GecersizNot>([] { Odev("Lab", 20, -1, 0); }));
    assert(firlatirMi<NotDefteriHatasi>([] { Proje("Proje", 40, 50, 150); }));
}

void testKarne() {
    NotDefteri d;
    d.ornekVeriEkle();
    std::ostringstream os;
    d.karneYazdir(os, "202612345");
    assert(os.str().find("80.0 (ham 90, 1 gün gecikme)") != std::string::npos);
    assert(os.str().find("Ortalama: 82.4  Harf: BB") != std::string::npos);
    assert(os.str().find("GANO: 3.00") != std::string::npos);
    assert(firlatirMi<OgrenciBulunamadi>([&] { d.karneYazdir(os, "999999999"); }));

    Karne bos;
    assert(yakin(bos.gano(), 0));
}

void testAlgoritmalar() {
    std::vector<int> v{3, 1, 2};
    sirala(v, [](int a, int b) { return a < b; });
    assert((v == std::vector<int>{1, 2, 3}));
    assert(filtrele(v, [](int x) { return x > 1; }).size() == 2);

    std::vector<int> bos;
    sirala(bos, [](int a, int b) { return a < b; });
    assert(bos.empty());
}

void testObek() {
    Obek<int> o;
    assert(o.bosMu());
    for (int x : {5, 9, 1, 7}) o.ekle(x);
    assert(o.enBuyukCikar() == 9);
    assert(o.enBuyukCikar() == 7);
    assert(o.enBuyukCikar() == 5);
    assert(o.enBuyukCikar() == 1);
    assert(o.bosMu());
}

void testAgac() {
    AramaAgaci<int> a;
    assert(a.bosMu());
    for (int x : {5, 2, 8, 1}) a.ekle(x);
    std::string sira;
    a.icSira([&sira](int x) { sira += std::to_string(x); });
    assert(sira == "1258");

    Ogrenci cetin("202600001", "Elif", "Çetin");
    Ogrenci dogan("202600002", "Burak", "Doğan");
    Ogrenci can("202600003", "Ali", "Can");
    assert(SoyadaGore{&can} < SoyadaGore{&cetin});
    assert(SoyadaGore{&cetin} < SoyadaGore{&dogan});
}

void testHashTablosu() {
    HashTablosu<std::string, int> h;
    assert(h.bul("yok") == nullptr);
    for (int i = 0; i < 1000; ++i) h.ekle(std::to_string(i), i);
    assert(h.boyut() == 1000);
    assert(*h.bul("0") == 0);
    assert(*h.bul("999") == 999);
    assert(h.bul("1000") == nullptr);
}

void testRaporlar() {
    NotDefteri d;
    d.ornekVeriEkle();
    std::ostringstream onur;
    d.onurListesi(onur, 1);
    assert(onur.str().find("1. Elif Çetin  GANO 4.00") != std::string::npos);
    assert(onur.str().find("2.") == std::string::npos);

    std::ostringstream rapor;
    d.dersRaporu(rapor, "BILB2001");
    assert(rapor.str().find("Kalanlar (1):\n  Burak Doğan") != std::string::npos);
}

int main() {
    testOgrenci();
    testDegerlendirme();
    testDersKaydi();
    testHarfNotu();
    testListe();
    testNotDefteri();
    testHatalar();
    testKarne();
    testAlgoritmalar();
    testObek();
    testAgac();
    testHashTablosu();
    testRaporlar();
    std::cout << "Tüm testler geçti\n";
}