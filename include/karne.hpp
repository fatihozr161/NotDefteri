#pragma once
#include <memory>
#include <vector>
#include "ders_kaydi.hpp"

namespace okul {

    class Karne {
    public:
        DersKaydi& dersEkle(std::shared_ptr<const DersTanimi> ders);
        double gano() const;
        const std::vector<DersKaydi>& kayitlar() const { return kayitlar_; }

    private:
        std::vector<DersKaydi> kayitlar_;
    };

}