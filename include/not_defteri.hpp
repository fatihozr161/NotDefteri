#pragma once
#include <cstddef>
#include <memory>
#include <ostream>
#include <string>
#include <vector>
#include "hash_tablosu.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

namespace okul {

    class NotDefteri {
    public:
        void ogrenciEkle(const Ogrenci& o);
        void dersEkle(const std::string& kod, const std::string& ad, int kredi);
        void derseKaydet(const std::string& no, const std::string& kod);
        void notGir(const std::string& no, const std::string& kod,
                    std::unique_ptr<Degerlendirme> d);
        void ornekVeriEkle();

        void karneYazdir(std::ostream& os, const std::string& no) const;
        void dersRaporu(std::ostream& os, const std::string& kod) const;
        void onurListesi(std::ostream& os, int n) const;
        void alfabetikListe(std::ostream& os) const;

        const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
        const DersKaydi& kayitBul(const std::string& no, const std::string& kod) const;

    private:
        struct OgrenciKarnesi {
            const Ogrenci* ogrenci;
            Karne karne;
        };

        std::size_t siraBul(const std::string& no) const;
        std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

        Liste<Ogrenci> ogrenciler_;
        std::vector<OgrenciKarnesi> karneler_;
        HashTablosu<std::string, std::size_t> numaralar_;
        std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    };

}