#include "odev.hpp"
#include <sstream>
#include <utility>

namespace okul {

    Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
        : Degerlendirme(std::move(ad), agirlik), ham_(dogrula(ham)), gecikmeGun_(gecikmeGun) {}

    double Odev::puan() const {
        double p = ham_ - 10.0 * gecikmeGun_;
        return p < 0 ? 0 : p;
    }

    std::string Odev::tur() const {
        return "Ödev";
    }

    std::string Odev::detay() const {
        if (gecikmeGun_ == 0) return "";
        std::ostringstream os;
        os << "(ham " << ham_ << ", " << gecikmeGun_ << " gün gecikme)";
        return os.str();
    }

}