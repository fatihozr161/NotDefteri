#include <iostream>
#include "ogrenci.hpp"

int main() {
    okul::Ogrenci a("202612345", "Ayşe", "Yılmaz");
    okul::Ogrenci b("12", "", "Yılmaz");
    std::cout << a.gecerliMi() << '\n';
    std::cout << b.gecerliMi() << '\n';
}