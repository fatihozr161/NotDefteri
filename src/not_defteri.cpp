#include "not_defteri.hpp"
#include <iomanip>
#include <utility>
#include "harf_notu.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace okul {

const Ogrenci* NotDefteri::ogrenciBul(const std::string& no) const {
    for (const auto& o : ogrenciler_) {
        if (o.no() == no) return &o;
    }
    return nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) return d;
    }
    return nullptr;
}

const DersKaydi* NotDefteri::kayitBul(const std::string& no, const std::string& kod) const {
    for (const auto& k : karneler_) {
        if (k.no == no) return k.karne.bul(kod);
    }
    return nullptr;
}

bool NotDefteri::ogrenciEkle(const Ogrenci& o) {
    if (!o.gecerliMi() || ogrenciBul(o.no()) != nullptr) return false;
    ogrenciler_.ekleSona(o);
    karneler_.push_back(OgrenciKarnesi{o.no(), Karne{}});
    return true;
}

bool NotDefteri::dersEkle(const std::string& kod, const std::string& ad, int kredi) {
    if (kod.empty() || ad.empty() || kredi <= 0 || dersBul(kod) != nullptr) return false;
    dersler_.push_back(std::make_shared<const DersTanimi>(DersTanimi{kod, ad, kredi}));
    return true;
}

bool NotDefteri::derseKaydet(const std::string& no, const std::string& kod) {
    auto ders = dersBul(kod);
    if (ders == nullptr) return false;
    for (auto& k : karneler_) {
        if (k.no == no) {
            if (k.karne.bul(kod) != nullptr) return false;
            k.karne.dersEkle(ders);
            return true;
        }
    }
    return false;
}

bool NotDefteri::notGir(const std::string& no, const std::string& kod,
                        std::unique_ptr<Degerlendirme> d) {
    for (auto& k : karneler_) {
        if (k.no == no) {
            DersKaydi* kayit = k.karne.bul(kod);
            if (kayit == nullptr) return false;
            if (d->agirlik() <= 0) return false;
            if (kayit->agirlikToplami() + d->agirlik() > 100.01) return false;
            *kayit += std::move(d);
            return true;
        }
    }
    return false;
}

bool NotDefteri::karneYazdir(std::ostream& os, const std::string& no) const {
    const Ogrenci* o = ogrenciBul(no);
    if (o == nullptr) return false;
    os << "--- Karne: " << *o << " ---\n" << std::fixed;
    for (const auto& k : karneler_) {
        if (k.no != no) continue;
        for (const auto& kayit : k.karne.kayitlar()) {
            os << kayit.ders().kod << ' ' << kayit.ders().ad << " ("
               << kayit.ders().kredi << " kredi)\n";
            for (const auto& d : kayit.bilesenler()) {
                os << "  " << d->tur() << " - " << d->ad() << " %"
                   << std::setprecision(0) << d->agirlik() << "  "
                   << std::setprecision(1) << d->puan() << '\n';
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
    return true;
}

bool NotDefteri::dersRaporu(std::ostream& os, const std::string& kod) const {
    auto ders = dersBul(kod);
    if (ders == nullptr) return false;
    os << "--- Ders raporu: " << ders->kod << ' ' << ders->ad << " ---\n"
       << std::fixed << std::setprecision(1);
    int sayi = 0;
    double toplam = 0, enYuksek = 0, enDusuk = 0;
    for (const auto& o : ogrenciler_) {
        const DersKaydi* kayit = kayitBul(o.no(), kod);
        if (kayit == nullptr) continue;
        double ort = kayit->ortalama();
        os << "  " << o << "  " << ort << "  " << harfNotu(ort) << '\n';
        if (sayi == 0 || ort > enYuksek) enYuksek = ort;
        if (sayi == 0 || ort < enDusuk) enDusuk = ort;
        toplam += ort;
        ++sayi;
    }
    if (sayi == 0) {
        os << "Bu derse kayıtlı öğrenci yok.\n";
        return true;
    }
    os << "Ortalama: " << toplam / sayi << "  En yüksek: " << enYuksek
       << "  En düşük: " << enDusuk << '\n';
    return true;
}

void NotDefteri::ornekVeriEkle() {
    if (!ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"))) return;
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));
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
}

}