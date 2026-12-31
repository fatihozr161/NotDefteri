#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

    template<typename T>
    class Obek {
    public:
        void ekle(const T& deger) {
            veri_.push_back(deger);
            std::size_t i = veri_.size() - 1;
            while (i > 0 && veri_[(i - 1) / 2] < veri_[i]) {
                std::swap(veri_[(i - 1) / 2], veri_[i]);
                i = (i - 1) / 2;
            }
        }

        T enBuyukCikar() {
            T sonuc = veri_[0];
            veri_[0] = veri_.back();
            veri_.pop_back();
            asagiSiz(0);
            return sonuc;
        }

        std::size_t boyut() const { return veri_.size(); }
        bool bosMu() const { return veri_.empty(); }

    private:
        void asagiSiz(std::size_t i) {
            std::size_t buyuk = i;
            std::size_t sol = 2 * i + 1;
            std::size_t sag = 2 * i + 2;
            if (sol < veri_.size() && veri_[buyuk] < veri_[sol]) buyuk = sol;
            if (sag < veri_.size() && veri_[buyuk] < veri_[sag]) buyuk = sag;
            if (buyuk != i) {
                std::swap(veri_[i], veri_[buyuk]);
                asagiSiz(buyuk);
            }
        }

        std::vector<T> veri_;
    };

}