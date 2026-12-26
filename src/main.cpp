#include "harf_notu.hpp"
#include "not_defteri.hpp"

#include <iomanip>
#include <iostream>
#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

int sayiOku() {
    int deger = 0;
    while (!(std::cin >> deger)) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Lütfen geçerli bir sayı girin: ";
    }
    std::cin.ignore(10000, '\n');
    return deger;
}

double ondalikOku() {
    double deger = 0.0;
    while (!(std::cin >> deger)) {
        if (std::cin.eof()) {
            return 0.0;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Lütfen geçerli bir sayı girin: ";
    }
    std::cin.ignore(10000, '\n');
    return deger;
}

std::string satirOku(const char* istem) {
    std::cout << istem;
    std::string satir;
    std::getline(std::cin, satir);
    return satir;
}

void menuYazdir() {
    std::cout << "\n====== NotDefteri ======\n"
              << " 1) Öğrenci ekle       2) Ders tanımla       3) Derse kaydet\n"
              << " 4) Not gir            5) Karne göster       6) Ders raporu\n"
              << " 7) Örnek veri yükle   8) Öğrencileri listele 9) Onur listesi\n"
              << "10) Dosyaya kaydet    11) Dosyadan yükle     0) Çıkış\n"
              << "Seçiminiz: ";
}

void ogrenciEkleEkrani(okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no (9 haneli rakam): ");
    const std::string ad = satirOku("Ad: ");
    const std::string soyad = satirOku("Soyad: ");

    okul::Ogrenci yeni(no, ad, soyad);
    if (!yeni.gecerliMi()) {
        std::cout << "Geçersiz öğrenci bilgisi (no 9 haneli rakam olmalı, ad ve soyad boş olamaz).\n";
        return;
    }
    if (defter.ogrenciEkle(yeni)) {
        std::cout << "Öğrenci eklendi: " << yeni << '\n';
    } else {
        std::cout << "Bu öğrenci numarası zaten kayıtlı: " << no << '\n';
    }
}

void dersTanimlaEkrani(okul::NotDefteri& defter) {
    const std::string kod = satirOku("Ders kodu (örn. BILB2001): ");
    const std::string ad = satirOku("Ders adı: ");
    std::cout << "Kredi: ";
    const int kredi = sayiOku();

    if (defter.dersBul(kod) != nullptr) {
        std::cout << "Bu ders kodu zaten tanımlı: " << kod << '\n';
        return;
    }
    auto ders = defter.dersEkle(kod, ad, kredi);
    if (ders) {
        std::cout << "Ders tanımlandı: " << *ders << '\n';
    } else {
        std::cout << "Geçersiz ders bilgisi (kod/ad boş olamaz, kredi > 0 olmalı).\n";
    }
}

void derseKaydetEkrani(okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no: ");
    const std::string kod = satirOku("Ders kodu: ");
    try {
        defter.derseKaydet(no, kod);
        std::cout << "Kayıt tamamlandı: " << no << " -> " << kod << '\n';
    } catch (const okul::NotDefteriHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
}

void notGirEkrani(okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no: ");
    const std::string kod = satirOku("Ders kodu: ");
    std::cout << "Değerlendirme türü (1: Sınav, 2: Ödev, 3: Proje): ";
    const int tur = sayiOku();
    if (tur < 1 || tur > 3) {
        std::cout << "Geçersiz değerlendirme türü.\n";
        return;
    }

    const std::string ad = satirOku("Değerlendirme adı: ");
    std::cout << "Ağırlık (%): ";
    const double agirlik = ondalikOku();

    try {
        if (tur == 1) {
            std::cout << "Ham puan (0-100): ";
            const double ham = ondalikOku();
            defter.sinavNotuEkle(no, kod, ad, agirlik, ham);
        } else if (tur == 2) {
            std::cout << "Ham puan (0-100): ";
            const double ham = ondalikOku();
            std::cout << "Gecikme günü: ";
            const int gecikme = sayiOku();
            defter.odevNotuEkle(no, kod, ad, agirlik, ham, gecikme);
        } else {
            std::cout << "Rapor puanı (%40, 0-100): ";
            const double rapor = ondalikOku();
            std::cout << "Sunum puanı (%60, 0-100): ";
            const double sunum = ondalikOku();
            defter.projeNotuEkle(no, kod, ad, agirlik, rapor, sunum);
        }
        std::cout << "Not kaydedildi.\n";
        if (const auto* karne = defter.karneBul(no)) {
            if (const auto* kayit = karne->kayitBul(kod); kayit != nullptr && !kayit->agirlikUygunMu()) {
                std::cout << "Uyarı: " << kod << " ağırlık toplamı %"
                          << std::fixed << std::setprecision(1) << kayit->agirlikToplami()
                          << " (100 değil).\n";
            }
        }
    } catch (const okul::NotDefteriHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
}

void karneGosterEkrani(const okul::NotDefteri& defter) {
    const std::string no = satirOku("Öğrenci no: ");
    const okul::Ogrenci* ogr = defter.ogrenciBul(no);
    if (ogr == nullptr) {
        std::cout << "Öğrenci bulunamadı: " << no << '\n';
        return;
    }
    const okul::Karne* karne = defter.karneBul(no);
    if (karne == nullptr || karne->kayitlar().empty()) {
        std::cout << "--- Karne: " << *ogr << " ---\nKayıtlı ders bulunmuyor.\n";
        return;
    }

    std::cout << "--- Karne: " << *ogr << " ---\n";
    for (const auto& kayit : karne->kayitlar()) {
        std::cout << *kayit.ders() << '\n';
        for (const auto& bilesen : kayit.bilesenler()) {
            std::cout << "  " << *bilesen << '\n';
        }
        if (!kayit.agirlikUygunMu()) {
            std::cout << "  [Uyarı] Ağırlık toplamı %"
                      << std::fixed << std::setprecision(1) << kayit.agirlikToplami()
                      << " (100 değil!)\n";
        }
        std::cout << "Ortalama: " << std::fixed << std::setprecision(1) << kayit.ortalama()
                  << "  Harf: " << kayit.harf() << '\n';
    }
    std::cout << "GANO: " << std::fixed << std::setprecision(2) << karne->gano() << '\n';
}

void dersRaporuEkrani(const okul::NotDefteri& defter) {
    const std::string kod = satirOku("Ders kodu: ");
    try {
        const okul::DersRaporu rapor = defter.dersRaporu(kod);
        std::cout << "--- Ders Raporu: " << rapor.dersKodu << " " << rapor.dersAdi << " ---\n";
        if (rapor.ogrenciSayisi == 0) {
            std::cout << "Bu derse kayıtlı öğrenci bulunmuyor.\n";
            return;
        }
        std::cout << std::fixed << std::setprecision(1)
                  << "Kayıtlı öğrenci: " << rapor.ogrenciSayisi << '\n'
                  << "Sınıf ortalaması: " << rapor.ortalama << '\n'
                  << "En yüksek: " << rapor.enYuksek << "  En düşük: " << rapor.enDusuk << '\n';

        std::cout << "Ortalamaya göre sıralı liste:\n";
        for (const auto& s : rapor.siraliSonuclar) {
            std::cout << "  - " << s.adSoyad << " (" << s.ogrenciNo << "): "
                      << s.ortalama << " (" << s.harf << ")\n";
        }

        std::cout << "Kalanlar (FF): ";
        if (rapor.kalanlar.empty()) {
            std::cout << "Yok\n";
        } else {
            std::cout << '\n';
            for (const auto& s : rapor.kalanlar) {
                std::cout << "  - " << s.adSoyad << " (" << s.ogrenciNo << "): "
                          << s.ortalama << '\n';
            }
        }

        std::cout << "Harf notu histogramı:\n";
        for (const auto& [harf, adet] : rapor.harfHistogrami) {
            std::cout << "  " << harf << ": " << adet << '\n';
        }
    } catch (const okul::NotDefteriHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
}

void ogrencileriListeleEkrani(const okul::NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) {
        std::cout << "Kayıtlı öğrenci bulunmuyor.\n";
        return;
    }
    std::cout << "--- Öğrenci Listesi (ekleme sırasıyla) ---\n";
    for (const auto& o : defter.ogrenciler()) {
        std::cout << "  " << o << '\n';
    }
}

void onurListesiEkrani(const okul::NotDefteri& defter) {
    std::cout << "Kaç öğrenci listelensin (N): ";
    const int n = sayiOku();
    if (n <= 0) {
        std::cout << "Geçerli bir sayı girin.\n";
        return;
    }
    const auto liste = defter.onurListesi(static_cast<std::size_t>(n));
    if (liste.empty()) {
        std::cout << "Onur listesi için notlandırılmış öğrenci bulunmuyor.\n";
        return;
    }
    std::cout << "--- Onur Listesi (İlk " << liste.size() << ") ---\n";
    std::size_t sira = 1;
    for (const auto& [gano, no] : liste) {
        const auto* ogr = defter.ogrenciBul(no);
        std::cout << "  " << sira++ << ") ";
        if (ogr != nullptr) {
            std::cout << *ogr;
        } else {
            std::cout << no;
        }
        std::cout << "  GANO: " << std::fixed << std::setprecision(2) << gano << '\n';
    }
}

void dosyayaKaydetEkrani(const okul::NotDefteri& defter) {
    std::string yol = satirOku("Dosya adı (boş bırakılırsa notdefteri_veri.txt): ");
    if (yol.empty()) {
        yol = "notdefteri_veri.txt";
    }
    try {
        defter.dosyayaKaydet(yol);
        std::cout << "Veriler kaydedildi: " << yol << '\n';
    } catch (const okul::NotDefteriHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
}

void dosyadanYukleEkrani(okul::NotDefteri& defter) {
    std::string yol = satirOku("Dosya adı (boş bırakılırsa notdefteri_veri.txt): ");
    if (yol.empty()) {
        yol = "notdefteri_veri.txt";
    }
    try {
        defter.dosyadanYukle(yol);
        std::cout << "Veriler yüklendi (" << defter.ogrenciSayisi() << " öğrenci, "
                  << defter.dersler().size() << " ders).\n";
    } catch (const okul::NotDefteriHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    okul::NotDefteri defter;

    while (true) {
        menuYazdir();
        const int secim = sayiOku();
        if (secim == 0) {
            std::cout << "Programdan çıkılıyor.\n";
            break;
        }

        switch (secim) {
            case 1:
                ogrenciEkleEkrani(defter);
                break;
            case 2:
                dersTanimlaEkrani(defter);
                break;
            case 3:
                derseKaydetEkrani(defter);
                break;
            case 4:
                notGirEkrani(defter);
                break;
            case 5:
                karneGosterEkrani(defter);
                break;
            case 6:
                dersRaporuEkrani(defter);
                break;
            case 7: {
                const std::size_t onceki = defter.ogrenciSayisi();
                defter.ornekVeriEkle();
                const std::size_t eklenen = defter.ogrenciSayisi() - onceki;
                std::cout << "Örnek veri yüklendi (" << eklenen << " yeni öğrenci eklendi).\n";
                break;
            }
            case 8:
                ogrencileriListeleEkrani(defter);
                break;
            case 9:
                onurListesiEkrani(defter);
                break;
            case 10:
                dosyayaKaydetEkrani(defter);
                break;
            case 11:
                dosyadanYukleEkrani(defter);
                break;
            default:
                std::cout << "Geçersiz seçim. Lütfen 0-11 arasında bir seçenek girin.\n";
                break;
        }
    }

    return 0;
}
