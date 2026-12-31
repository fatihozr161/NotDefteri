#include "not_defteri.hpp"
#include <iomanip>
#include <utility>
#include "agac.hpp"
#include "algoritmalar.hpp"
#include "harf_notu.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include "soyad_sirasi.hpp"

namespace okul {

std::size_t NotDefteri::siraBul(const std::string& no) const {
    const std::size_t* sira = numaralar_.bul(no);
    if (sira == nullptr) throw OgrenciBulunamadi(no);
    return *sira;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) return d;
    }
    return nullptr;
}

const DersKaydi& NotDefteri::kayitBul(const std::string& no, const std::string& kod) const {
    const DersKaydi* kayit = karneler_[siraBul(no)].karne.bul(kod);
    if (kayit == nullptr) throw KayitHatasi("Öğrenci bu derse kayıtlı değil: " + kod);
    return *kayit;
}

void NotDefteri::ogrenciEkle(const Ogrenci& o) {
    if (!o.gecerliMi()) {
        throw KayitHatasi("Geçersiz öğrenci: numara 9 rakam olmalı, ad ve soyad boş olamaz.");
    }
    if (numaralar_.bul(o.no()) != nullptr) {
        throw KayitHatasi("Bu numara zaten kayıtlı: " + o.no());
    }
    ogrenciler_.ekleSona(o);
    karneler_.push_back(OgrenciKarnesi{&ogrenciler_.son(), Karne{}});
    numaralar_.ekle(o.no(), karneler_.size() - 1);
}

void NotDefteri::dersEkle(const std::string& kod, const std::string& ad, int kredi) {
    if (kod.empty() || ad.empty() || kredi <= 0) {
        throw KayitHatasi("Ders kodu ve adı boş olamaz, kredi pozitif olmalı.");
    }
    if (dersBul(kod) != nullptr) throw KayitHatasi("Bu ders zaten tanımlı: " + kod);
    dersler_.push_back(std::make_shared<const DersTanimi>(DersTanimi{kod, ad, kredi}));
}

void NotDefteri::derseKaydet(const std::string& no, const std::string& kod) {
    Karne& karne = karneler_[siraBul(no)].karne;
    auto ders = dersBul(kod);
    if (ders == nullptr) throw DersBulunamadi(kod);
    if (karne.bul(kod) != nullptr) throw KayitHatasi("Öğrenci bu derse zaten kayıtlı: " + kod);
    karne.dersEkle(ders);
}

void NotDefteri::notGir(const std::string& no, const std::string& kod,
                        std::unique_ptr<Degerlendirme> d) {
    DersKaydi* kayit = karneler_[siraBul(no)].karne.bul(kod);
    if (kayit == nullptr) throw KayitHatasi("Öğrenci bu derse kayıtlı değil: " + kod);
    if (d->agirlik() <= 0 || kayit->agirlikToplami() + d->agirlik() > 100.01) {
        throw AgirlikHatasi();
    }
    *kayit += std::move(d);
}

void NotDefteri::karneYazdir(std::ostream& os, const std::string& no) const {
    const OgrenciKarnesi& k = karneler_[siraBul(no)];
    os << "--- Karne: " << *k.ogrenci << " ---\n" << std::fixed;
    for (const auto& kayit : k.karne.kayitlar()) {
        os << kayit.ders().kod << ' ' << kayit.ders().ad << " ("
           << kayit.ders().kredi << " kredi)\n";
        for (const auto& d : kayit.bilesenler()) {
            os << "  " << d->tur() << " - " << d->ad() << " %"
               << std::setprecision(0) << d->agirlik() << "  "
               << std::setprecision(1) << d->puan() << ' ' << d->detay() << '\n';
        }
        os << "  Ortalama: " << std::setprecision(1) << kayit.ortalama()
           << "  Harf: " << harfNotu(kayit.ortalama()) << '\n';
        if (!kayit.agirlikTamMi()) {
            os << "  UYARI: ağırlık toplamı %" << std::setprecision(0)
               << kayit.agirlikToplami() << ", 100 olmalı\n";
        }
    }
    os << "GANO: " << std::setprecision(2) << k.karne.gano() << '\n';
}

void NotDefteri::dersRaporu(std::ostream& os, const std::string& kod) const {
    auto ders = dersBul(kod);
    if (ders == nullptr) throw DersBulunamadi(kod);
    os << "--- Ders raporu: " << ders->kod << ' ' << ders->ad << " ---\n"
       << std::fixed << std::setprecision(1);

    struct Satir {
        const Ogrenci* ogrenci;
        double ortalama;
    };
    std::vector<Satir> satirlar;
    double toplam = 0;
    for (const auto& k : karneler_) {
        const DersKaydi* kayit = k.karne.bul(kod);
        if (kayit == nullptr) continue;
        satirlar.push_back(Satir{k.ogrenci, kayit->ortalama()});
        toplam += kayit->ortalama();
    }
    if (satirlar.empty()) {
        os << "Bu derse kayıtlı öğrenci yok.\n";
        return;
    }

    sirala(satirlar, [](const Satir& a, const Satir& b) { return a.ortalama > b.ortalama; });
    for (const auto& s : satirlar) {
        os << "  " << s.ortalama << "  " << harfNotu(s.ortalama) << "  " << *s.ogrenci << '\n';
    }
    os << "Ortalama: " << toplam / static_cast<double>(satirlar.size())
       << "  En yüksek: " << satirlar.front().ortalama
       << "  En düşük: " << satirlar.back().ortalama << '\n';

    auto kalanlar = filtrele(satirlar, [](const Satir& s) { return yuvarla(s.ortalama) < 60; });
    os << "Kalanlar (" << kalanlar.size() << "):\n";
    for (const auto& s : kalanlar) {
        os << "  " << *s.ogrenci << '\n';
    }

    os << "Harf dağılımı:\n";
    for (const std::string harf : {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"}) {
        auto grup = filtrele(satirlar, [&harf](const Satir& s) {
            return harfNotu(s.ortalama) == harf;
        });
        os << "  " << harf << " | " << std::string(grup.size(), '#') << '\n';
    }
}

void NotDefteri::onurListesi(std::ostream& os, int n) const {
    Obek<std::pair<double, std::string>> obek;
    for (const auto& k : karneler_) {
        if (k.karne.kayitlar().empty()) continue;
        obek.ekle({k.karne.gano(), k.ogrenci->ad() + " " + k.ogrenci->soyad()});
    }
    os << "--- Onur listesi ---\n" << std::fixed << std::setprecision(2);
    for (int i = 1; i <= n && !obek.bosMu(); ++i) {
        auto birinci = obek.enBuyukCikar();
        os << i << ". " << birinci.second << "  GANO " << birinci.first << '\n';
    }
}

void NotDefteri::alfabetikListe(std::ostream& os) const {
    AramaAgaci<SoyadaGore> agac;
    for (const auto& o : ogrenciler_) {
        agac.ekle(SoyadaGore{&o});
    }
    os << "--- Alfabetik liste ---\n";
    agac.icSira([&os](const SoyadaGore& s) {
        os << s.ogrenci->soyad() << ", " << s.ogrenci->ad() << " (" << s.ogrenci->no() << ")\n";
    });
}

void NotDefteri::ornekVeriEkle() {
    if (!ogrenciler_.bosMu() || !dersler_.empty()) {
        throw KayitHatasi("Örnek veri yalnız boş deftere yüklenebilir.");
    }
    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));
    ogrenciEkle(Ogrenci("202612347", "Elif", "Çetin"));
    ogrenciEkle(Ogrenci("202612348", "Burak", "Doğan"));
    dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    dersEkle("MAT1001", "Matematik I", 4);

    derseKaydet("202612345", "BILB2001");
    notGir("202612345", "BILB2001", std::make_unique<Sinav>("Ara Sınav", 40, 78));
    notGir("202612345", "BILB2001", std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1));
    notGir("202612345", "BILB2001", std::make_unique<Proje>("Dönem Projesi", 40, 85, 90));

    derseKaydet("202612346", "BILB2001");
    notGir("202612346", "BILB2001", std::make_unique<Sinav>("Ara Sınav", 40, 55));
    notGir("202612346", "BILB2001", std::make_unique<Odev>("Lab Ödevleri", 20, 70, 0));
    notGir("202612346", "BILB2001", std::make_unique<Proje>("Dönem Projesi", 40, 60, 70));
    derseKaydet("202612346", "MAT1001");
    notGir("202612346", "MAT1001", std::make_unique<Sinav>("Ara Sınav", 40, 65));
    notGir("202612346", "MAT1001", std::make_unique<Sinav>("Final", 60, 80));

    derseKaydet("202612347", "BILB2001");
    notGir("202612347", "BILB2001", std::make_unique<Sinav>("Ara Sınav", 40, 95));
    notGir("202612347", "BILB2001", std::make_unique<Odev>("Lab Ödevleri", 20, 100, 0));
    notGir("202612347", "BILB2001", std::make_unique<Proje>("Dönem Projesi", 40, 90, 95));

    derseKaydet("202612348", "BILB2001");
    notGir("202612348", "BILB2001", std::make_unique<Sinav>("Ara Sınav", 40, 45));
    notGir("202612348", "BILB2001", std::make_unique<Odev>("Lab Ödevleri", 20, 60, 3));
    notGir("202612348", "BILB2001", std::make_unique<Proje>("Dönem Projesi", 40, 60, 60));
}

}