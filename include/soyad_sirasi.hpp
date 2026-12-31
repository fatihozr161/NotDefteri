#pragma once
#include <string>
#include "ogrenci.hpp"

namespace okul {

    struct SoyadaGore {
        const Ogrenci* ogrenci;
    };

    std::string siraAnahtari(const std::string& metin);
    bool operator<(const SoyadaGore& a, const SoyadaGore& b);

}