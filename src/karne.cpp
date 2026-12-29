#include "karne.hpp"
#include <utility>
#include "harf_notu.hpp"

namespace okul {

    DersKaydi& Karne::dersEkle(std::shared_ptr<const DersTanimi> ders) {
        kayitlar_.push_back(DersKaydi(std::move(ders)));
        return kayitlar_.back();
    }

    DersKaydi* Karne::bul(const std::string& kod) {
        for (auto& k : kayitlar_) {
            if (k.ders().kod == kod) return &k;
        }
        return nullptr;
    }

    const DersKaydi* Karne::bul(const std::string& kod) const {
        for (const auto& k : kayitlar_) {
            if (k.ders().kod == kod) return &k;
        }
        return nullptr;
    }

    double Karne::gano() const {
        double toplam = 0;
        int krediToplami = 0;
        for (const auto& k : kayitlar_) {
            toplam += katsayi(harfNotu(k.ortalama())) * k.ders().kredi;
            krediToplami += k.ders().kredi;
        }
        return krediToplami == 0 ? 0 : toplam / krediToplami;
    }

}