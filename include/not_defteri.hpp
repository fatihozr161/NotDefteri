#pragma once
#include <memory>
#include <ostream>
#include <string>
#include <vector>
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

namespace okul {

    class NotDefteri {
    public:
        bool ogrenciEkle(const Ogrenci& o);
        bool dersEkle(const std::string& kod, const std::string& ad, int kredi);
        bool derseKaydet(const std::string& no, const std::string& kod);
        bool notGir(const std::string& no, const std::string& kod,
                    std::unique_ptr<Degerlendirme> d);

        bool karneYazdir(std::ostream& os, const std::string& no) const;
        bool dersRaporu(std::ostream& os, const std::string& kod) const;
        void ornekVeriEkle();

        const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
        const DersKaydi* kayitBul(const std::string& no, const std::string& kod) const;

    private:
        struct OgrenciKarnesi {
            std::string no;
            Karne karne;
        };

        const Ogrenci* ogrenciBul(const std::string& no) const;
        std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

        Liste<Ogrenci> ogrenciler_;
        std::vector<std::shared_ptr<const DersTanimi>> dersler_;
        std::vector<OgrenciKarnesi> karneler_;
    };

}