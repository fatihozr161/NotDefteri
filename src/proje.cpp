#include "proje.hpp"
#include <utility>

namespace okul {

    Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
        : Degerlendirme(std::move(ad), agirlik), rapor_(dogrula(rapor)), sunum_(dogrula(sunum)) {}

    double Proje::puan() const {
        return rapor_ * 0.4 + sunum_ * 0.6;
    }

    std::string Proje::tur() const {
        return "Proje";
    }

}