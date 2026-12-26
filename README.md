# NotDefteri — Öğrenci Not Yönetim Sistemi (Proje 1)

Karadeniz Teknik Üniversitesi Bilgisayar Bilimleri Bölümü **BILB2001 Yazılım Geliştirme I** dersi kapsamında **C++20** ve **CMake 3.20+** ile geliştirilmiş, **RAII** tabanlı bellek yönetimi, özel şablon veri yapıları ve çokbiçimli değerlendirme hiyerarşisi kullanan konsol tabanlı öğrenci not yönetim uygulamasıdır.

---

## Ekip Üyeleri

| Ad Soyad | Öğrenci No | Rol / Sorumluluk |
| :--- | :--- | :--- |
| **Selçuk İsa Şahin** | **439228** | Çekirdek mimari (`okul`), şablon kaplar, algoritmalar, dosya akışları, testler ve dokümantasyon |

---

## Klasör Yapısı

Tüm sınıflar ve şablonlar `okul` ad uzayı (`namespace okul`) altında yer alır. Kod tabanında ham `new`, `delete`, `#pragma` veya başlık dosyasında `using namespace std;` bulunmamaktadır.

```text
NotDefteri/
├── .gitignore
├── CMakeLists.txt               # CMake 3.20+ yapılandırması (cekirdek, uygulama, testler)
├── README.md
├── include/
│   ├── ogrenci.hpp              # Doğrulayan Ogrenci sınıfı, ==, <=>, << (Z1, Z6)
│   ├── ders_tanimi.hpp          # DersTanimi yapısı; shared_ptr ile paylaşılır (Z2)
│   ├── degerlendirme.hpp        # Soyut Degerlendirme taban sınıfı (Z3)
│   ├── sinav.hpp                # Sinav türetilmiş sınıfı (Z3)
│   ├── odev.hpp                 # Gecikme cezalı Odev sınıfı (Z3)
│   ├── proje.hpp                # Rapor (%40) + sunum (%60) Proje sınıfı (Z3)
│   ├── ders_kaydi.hpp           # shared_ptr<const DersTanimi> + unique_ptr<Degerlendirme> (Z4, Z6)
│   ├── harf_notu.hpp            # harfNotu(), harfKatsayisi(), yuvarlama (Z5)
│   ├── karne.hpp                # Öğrencinin ders kayıtları ve GANO hesabı (Z5)
│   ├── liste.hpp                # Liste<T>, ListeYineleyici<T>, ListeSabitYineleyici<T> (Z7)
│   ├── obek.hpp                 # İkili maks-öbek Obek<T> şablonu (E1)
│   ├── hash_tablosu.hpp         # FNV-1a O(1) HashTablosu<Anahtar, Deger> şablonu (E3)
│   ├── hatalar.hpp              # NotDefteriHatasi istisna hiyerarşisi (E4)
│   ├── algoritmalar.hpp         # filtrele, topla, sirala generic algoritmaları (E5)
│   └── not_defteri.hpp          # NotDefteri yönetim sınıfı ve raporlar (Z8, E1, E3-E6)
├── src/
│   ├── ogrenci.cpp
│   ├── ders_tanimi.cpp
│   ├── degerlendirme.cpp
│   ├── sinav.cpp
│   ├── odev.cpp
│   ├── proje.cpp
│   ├── ders_kaydi.cpp
│   ├── harf_notu.cpp
│   ├── karne.cpp
│   ├── hatalar.cpp
│   ├── not_defteri.cpp
│   └── main.cpp                 # Kararlı konsol menüsü (Z8)
├── tests/
│   └── testler.cpp              # Sınır durumlarını kapsayan birim testleri (ctest)
└── docs/
    ├── sinif-diyagrami.png      # UML sınıf diyagramı (D4)
    └── rapor.pdf                # Teknik rapor ve YZ beyanı (D3)
```

---

## Tamamlanan Gereksinimler

### Zorunlu Gereksinimler (`Z1` – `Z8`)
- **Z1 (`Ogrenci`):** 9 haneli rakam numara ve boş olmayan ad/soyad doğrulaması; `gecerliMi()`.
- **Z2 (`DersTanimi`):** Aynı ders tanımı `std::shared_ptr<const DersTanimi>` ile kayıtlar arasında kopyalanmadan paylaşılır.
- **Z3 (Değerlendirme Hiyerarşisi):** Soyut `Degerlendirme` (`virtual ~Degerlendirme() = default`) ve `Sinav` (ham puan), `Odev` (gün başına -10 puan, en az 0), `Proje` (rapor %40 + sunum %60).
- **Z4 (`DersKaydi`):** `std::vector<std::unique_ptr<Degerlendirme>>` üzerinde tek döngüde sanal çağrıyla ağırlıklı ortalama; ağırlık toplamı 100 değilse uyarı verir.
- **Z5 (`harfNotu` & `Karne`):** AA 90+, BA 85+, BB 80+, CB 75+, CC 70+, DC 65+, DD 60+, FD 50+, FF tablosu (`std::round(x * 100) / 100` yuvarlama ile) ve 4'lük sistem kredi ağırlıklı `gano()`.
- **Z6 (Operatörler):** `Ogrenci` için `operator<<` ve numaraya göre `operator==`/`operator<=>`; `DersKaydi` için `operator+=`.
- **Z7 (`Liste<T>`):** `std::unique_ptr<Dugum<T>>` zincirli tek bağlı liste, gözlemci `son_` ile O(1) `ekleSona`, `begin()`/`end()` (değiştirilebilir ve `const`) ile `for (const auto& o : ogrenciler)`.
- **Z8 (Menü):** Hatalı girişlerde çökmeden toparlanan 11 seçenekli konsol menüsü ve `ornekVeriEkle()`.

### Tamamlanan Ek Puan Maddeleri (`+15 / +15`)
| Kod | Puan | Özellik | Uygulama |
| :--- | :---: | :--- | :--- |
| **E1** | **+3** | **Öbek ile Onur Listesi** | `Obek<std::pair<double, std::string>>` ile GANO'ya göre ilk `N` öğrenci. |
| **E3** | **+3** | **Hash Tablosu ile O(1) Arama** | `HashTablosu<std::string, const Ogrenci*>` ile numaraya göre O(1) gözlemci erişim. |
| **E4** | **+3** | **İstisna Sınıfları** | `NotDefteriHatasi` tabanından türeyen `GecersizNot`, `OgrenciBulunamadi`, `AgirlikHatasi`, `DosyaHatasi`. |
| **E5** | **+3** | **Generic Algoritmalar** | Kendi `sirala`, `filtrele`, `topla` şablonlarımızla ortalamaya göre sıralı liste, kalanlar (`FF`) ve harf notu histogramı. |
| **E6** | **+3** | **Dosya Akışları** | Tür etiketli metin dosyasına (`OGRENCI;`, `DERS;`, `KAYIT;`, `SINAV;`, `ODEV;`, `PROJE;`) atomik kaydetme ve geri yükleme. |

---

## Derleme, Çalıştırma ve Test Komutları

### macOS ve Linux (`g++` / `clang++`)
```bash
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure

# Sanitizer (ASan + UBSan) doğrulaması
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

### Windows (MinGW / LLVM-MinGW / Visual Studio 2022)
```powershell
# MinGW veya LLVM-MinGW
cmake -G "MinGW Makefiles" -S . -B build
cmake --build build
.\build\uygulama.exe
ctest --test-dir build --output-on-failure

# Visual Studio 2022 (MSVC)
cmake -S . -B build-msvc
cmake --build build-msvc --config Debug
ctest --test-dir build-msvc -C Debug --output-on-failure
.\build-msvc\Debug\uygulama.exe
```

---

## Örnek Veri ve Konsol Çıktısı

Menüden **`7) Örnek veri yükle`** seçildikten sonra **`5) Karne göster`** → `202612345`:

```text
--- Karne: Ayşe Yılmaz (202612345) ---
BILB2001  Yazılım Geliştirme I (5 kredi)
  Sınav  Ara Sınav  %40  78.0
  Ödev  Lab Ödevleri  %20  80.0 (ham 90, 1 gün gecikme)
  Proje  Dönem Projesi  %40  88.0 (rapor 85, sunum 90)
Ortalama: 82.4  Harf: BB
GANO: 3.00
```
