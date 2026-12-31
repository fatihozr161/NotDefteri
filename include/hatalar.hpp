#pragma once
#include <stdexcept>
#include <string>

namespace okul {

    class NotDefteriHatasi : public std::runtime_error {
    public:
        explicit NotDefteriHatasi(const std::string& mesaj) : std::runtime_error(mesaj) {}
    };

    class GecersizNot : public NotDefteriHatasi {
    public:
        GecersizNot() : NotDefteriHatasi("Geçersiz not: puan 0 ile 100 arasında olmalı.") {}
    };

    class OgrenciBulunamadi : public NotDefteriHatasi {
    public:
        explicit OgrenciBulunamadi(const std::string& no)
            : NotDefteriHatasi("Öğrenci bulunamadı: " + no) {}
    };

    class DersBulunamadi : public NotDefteriHatasi {
    public:
        explicit DersBulunamadi(const std::string& kod)
            : NotDefteriHatasi("Ders bulunamadı: " + kod) {}
    };

    class AgirlikHatasi : public NotDefteriHatasi {
    public:
        AgirlikHatasi() : NotDefteriHatasi("Ağırlık hatası: toplam 100'ü geçemez.") {}
    };

    class KayitHatasi : public NotDefteriHatasi {
    public:
        explicit KayitHatasi(const std::string& mesaj) : NotDefteriHatasi(mesaj) {}
    };

}