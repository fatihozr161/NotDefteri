#pragma once
#include <memory>

namespace okul {

    template<typename T>
    class AramaAgaci {
    public:
        void ekle(const T& deger) { ekle(kok_, deger); }

        template<typename Ziyaret>
        void icSira(Ziyaret ziyaret) const { icSira(kok_.get(), ziyaret); }

        bool bosMu() const { return kok_ == nullptr; }

    private:
        struct AgacDugumu {
            T deger;
            std::unique_ptr<AgacDugumu> sol;
            std::unique_ptr<AgacDugumu> sag;
        };

        void ekle(std::unique_ptr<AgacDugumu>& dal, const T& deger) {
            if (dal == nullptr) {
                dal = std::unique_ptr<AgacDugumu>(new AgacDugumu{deger, nullptr, nullptr});
            } else if (deger < dal->deger) {
                ekle(dal->sol, deger);
            } else {
                ekle(dal->sag, deger);
            }
        }

        template<typename Ziyaret>
        void icSira(const AgacDugumu* dal, Ziyaret& ziyaret) const {
            if (dal == nullptr) return;
            icSira(dal->sol.get(), ziyaret);
            ziyaret(dal->deger);
            icSira(dal->sag.get(), ziyaret);
        }

        std::unique_ptr<AgacDugumu> kok_;
    };

}