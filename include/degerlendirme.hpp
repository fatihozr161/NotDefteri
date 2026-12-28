#pragma once
#include <string>
#include <utility>

namespace okul {

    class Degerlendirme {
    public:
        Degerlendirme(std::string ad, double agirlik)
            : ad_(std::move(ad)), agirlik_(agirlik) {}
        virtual ~Degerlendirme() = default;

        virtual double puan() const = 0;
        virtual std::string tur() const = 0;

        const std::string& ad() const { return ad_; }
        double agirlik() const { return agirlik_; }

    private:
        std::string ad_;
        double agirlik_;
    };

}