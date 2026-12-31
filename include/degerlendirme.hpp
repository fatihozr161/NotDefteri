#pragma once
#include <string>
#include <utility>
#include "hatalar.hpp"

namespace okul {

    class Degerlendirme {
    public:
        Degerlendirme(std::string ad, double agirlik)
            : ad_(std::move(ad)), agirlik_(agirlik) {}
        virtual ~Degerlendirme() = default;

        virtual double puan() const = 0;
        virtual std::string tur() const = 0;
        virtual std::string detay() const { return ""; }

        const std::string& ad() const { return ad_; }
        double agirlik() const { return agirlik_; }

    protected:
        static double dogrula(double puan) {
            if (!(puan >= 0 && puan <= 100)) throw GecersizNot();
            return puan;
        }

    private:
        std::string ad_;
        double agirlik_;
    };

}