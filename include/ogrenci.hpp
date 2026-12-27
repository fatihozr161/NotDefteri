#pragma once
#include <string>

namespace okul {

    class Ogrenci {
    public:
        Ogrenci(std::string no, std::string ad, std::string soyad);

        const std::string& no() const { return no_; }
        const std::string& ad() const { return ad_; }
        const std::string& soyad() const { return soyad_; }

        bool gecerliMi() const;

    private:
        std::string no_;
        std::string ad_;
        std::string soyad_;
    };

}