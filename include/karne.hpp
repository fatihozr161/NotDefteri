#pragma once
#include <memory>
#include <string>
#include <vector>
#include "ders_kaydi.hpp"

namespace okul {

    class Karne {
    public:
        DersKaydi& dersEkle(std::shared_ptr<const DersTanimi> ders);
        DersKaydi* bul(const std::string& kod);
        const DersKaydi* bul(const std::string& kod) const;
        double gano() const;
        const std::vector<DersKaydi>& kayitlar() const { return kayitlar_; }

    private:
        std::vector<DersKaydi> kayitlar_;
    };

}