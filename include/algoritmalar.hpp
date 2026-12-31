#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

    template<typename T, typename Kosul>
    std::vector<T> filtrele(const std::vector<T>& veri, Kosul kosul) {
        std::vector<T> sonuc;
        for (const auto& x : veri) {
            if (kosul(x)) sonuc.push_back(x);
        }
        return sonuc;
    }

    template<typename T, typename Olcut>
    void sirala(std::vector<T>& veri, Olcut onceGelir) {
        for (std::size_t i = 0; i < veri.size(); ++i) {
            std::size_t secilen = i;
            for (std::size_t j = i + 1; j < veri.size(); ++j) {
                if (onceGelir(veri[j], veri[secilen])) secilen = j;
            }
            if (secilen != i) std::swap(veri[i], veri[secilen]);
        }
    }

}