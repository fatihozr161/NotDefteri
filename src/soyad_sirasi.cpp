#include "soyad_sirasi.hpp"
#include <cstddef>

namespace okul {

    std::string siraAnahtari(const std::string& metin) {
        static const std::string harfler[][2] = {
            {"Ç", "C~"}, {"Ğ", "G~"}, {"İ", "I~"}, {"Ö", "O~"}, {"Ş", "S~"}, {"Ü", "U~"},
            {"ç", "c~"}, {"ğ", "g~"}, {"ı", "h~"}, {"ö", "o~"}, {"ş", "s~"}, {"ü", "u~"}};
        std::string sonuc = metin;
        for (const auto& h : harfler) {
            std::size_t yer = sonuc.find(h[0]);
            while (yer != std::string::npos) {
                sonuc.replace(yer, h[0].size(), h[1]);
                yer = sonuc.find(h[0]);
            }
        }
        return sonuc;
    }

    bool operator<(const SoyadaGore& a, const SoyadaGore& b) {
        std::string sa = siraAnahtari(a.ogrenci->soyad());
        std::string sb = siraAnahtari(b.ogrenci->soyad());
        if (sa != sb) return sa < sb;
        return siraAnahtari(a.ogrenci->ad()) < siraAnahtari(b.ogrenci->ad());
    }

}