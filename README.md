# NotDefteri

KTÜ Bilgisayar Bilimleri, Yazılım Geliştirme I (BILB2001), 2026-2027 Güz dönem projesi, Proje 1.

Öğrencileri, dersleri ve notları tutan bir konsol uygulaması. Sınav, ödev ve proje notlarını kendi kuralına göre hesaplar; ders ortalamasını, harf notunu ve GANO'yu bulur. C++20 ile yazıldı.

## Ekip

| Ad Soyad | Öğrenci No |
|---|---|
| Muhammed Fatih Özer | 453698 |

Proje tek kişiliktir.

## Derleme ve çalıştırma

Gerekenler: C++20 destekleyen bir derleyici, CMake 3.20 veya üstü.

### macOS / Linux

```bash
cmake -S . -B build
cmake --build build
./build/uygulama
```

### Windows (MinGW)

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\uygulama.exe
```

CLion kullanıyorsanız klasörü proje olarak açıp `uygulama` hedefini çalıştırmak yeterlidir.

## Testler

```bash
ctest --test-dir build --output-on-failure
```

Testler `tests/testler.cpp` dosyasındadır ve `assert` ile yazılmıştır. Boş liste, sıfıra düşen ödev puanı, 100'ü geçen ağırlık ve kayıtlı olmayan öğrenci gibi sınır durumlarını da kapsar.

## Örnek veri

Menüden `7` seçilince 4 öğrenci, 2 ders ve notları yüklenir. Denemek için:

1. `7`: örnek veriyi yükler
2. `5`, sonra `202612345`: Ayşe'nin karnesi (ortalama 82.4, BB, GANO 3.00)
3. `6`, sonra `BILB2001`: ders raporu
4. `9`: alfabetik liste
5. `10`, sonra `3`: onur listesi

Veriler bellekte tutulur, program kapanınca silinir.

## Tamamlanan ek puan maddeleri

| Madde | Dosya | Menüde |
|---|---|---|
| E1 Onur listesi (öbek) | `obek.hpp` | 10 |
| E2 Alfabetik liste (ikili arama ağacı) | `agac.hpp`, `soyad_sirasi` | 9 |
| E3 Numaraya göre arama (hash tablosu) | `hash_tablosu.hpp` | 3, 4, 5 |
| E4 Hata sınıfları | `hatalar.hpp` | hatalı girişlerde |
| E5 Sıralama, kalanlar, harf dağılımı | `algoritmalar.hpp` | 6 |

## Belgeler

- [Rapor](docs/rapor.pdf)
- [Sınıf diyagramı](docs/sinif-diyagrami.png)
- Demo videosu: EKLENECEK

## Yapay zekâ kullanımı

Projede Claude kullanıldı. Kodun büyük bölümünü adım adım Claude yazdı; ben her adımı projeye ekledim, derledim, çalıştırdım ve ne işe yaradığını çalıştım. Ayrıntılar raporun "Kaynaklar ve YZ kullanımı" bölümündedir.
