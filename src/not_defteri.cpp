#include "not_defteri.hpp"
#include "algoritmalar.hpp"
#include "harf_notu.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <cmath>
#include <fstream>
#include <istream>
#include <ostream>
#include <sstream>
#include <utility>

namespace okul {

bool NotDefteri::ogrenciEkle(const Ogrenci& ogrenci) {
    if (!ogrenci.gecerliMi() || ogrenciBul(ogrenci.no()) != nullptr) {
        return false;
    }
    Ogrenci& eklenen = ogrenciler_.ekleSona(ogrenci);
    ogrenciIndeksi_.ekle(eklenen.no(), &eklenen);
    karneler_.emplace_back(eklenen.no());
    return true;
}

const Ogrenci* NotDefteri::ogrenciBul(const std::string& no) const {
    const Ogrenci* const* sonuc = ogrenciIndeksi_.ara(no);
    return sonuc != nullptr ? *sonuc : nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(std::string kod, std::string ad, int kredi) {
    DersTanimi taslak{std::move(kod), std::move(ad), kredi};
    if (!taslak.gecerliMi()) {
        return nullptr;
    }
    if (auto mevcut = dersBul(taslak.kod)) {
        return mevcut;
    }
    auto yeniDers = std::make_shared<const DersTanimi>(std::move(taslak));
    dersler_.push_back(yeniDers);
    return yeniDers;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d && d->kod == kod) {
            return d;
        }
    }
    return nullptr;
}

DersKaydi& NotDefteri::derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu) {
    auto ders = dersBul(dersKodu);
    if (!ders) {
        throw NotDefteriHatasi("Ders bulunamadı: " + dersKodu);
    }
    return derseKaydet(ogrenciNo, std::move(ders));
}

DersKaydi& NotDefteri::derseKaydet(const std::string& ogrenciNo, std::shared_ptr<const DersTanimi> ders) {
    if (!ders || !ders->gecerliMi()) {
        throw NotDefteriHatasi("Geçersiz ders tanımı.");
    }
    Karne* karne = karneBul(ogrenciNo);
    if (karne == nullptr) {
        throw OgrenciBulunamadi(ogrenciNo);
    }
    if (!dersBul(ders->kod)) {
        dersler_.push_back(ders);
    }
    return karne->kayitEkle(std::move(ders));
}

void NotDefteri::puaniDogrula(double puan) {
    if (std::isnan(puan) || puan < 0.0 || puan > 100.0) {
        throw GecersizNot(puan);
    }
}

void NotDefteri::agirlikDogrula(const DersKaydi& kayit, double yeniAgirlik) {
    const double mevcutToplam = kayit.agirlikToplami();
    if (std::isnan(yeniAgirlik) || yeniAgirlik <= 0.0 || mevcutToplam + yeniAgirlik > 100.0 + 1e-6) {
        const std::string kod = kayit.ders() ? kayit.ders()->kod : "";
        throw AgirlikHatasi(kod, mevcutToplam + yeniAgirlik);
    }
}

DersKaydi& NotDefteri::kaydiGetirVeyaFirlat(const std::string& ogrenciNo, const std::string& dersKodu) {
    Karne* karne = karneBul(ogrenciNo);
    if (karne == nullptr) {
        throw OgrenciBulunamadi(ogrenciNo);
    }
    DersKaydi* kayit = karne->kayitBul(dersKodu);
    if (kayit == nullptr) {
        throw NotDefteriHatasi("Öğrenci (" + ogrenciNo + ") bu derse kayıtlı değil: " + dersKodu);
    }
    return *kayit;
}

void NotDefteri::sinavNotuEkle(const std::string& ogrenciNo, const std::string& dersKodu,
                                std::string ad, double agirlik, double hamPuan) {
    DersKaydi& kayit = kaydiGetirVeyaFirlat(ogrenciNo, dersKodu);
    puaniDogrula(hamPuan);
    agirlikDogrula(kayit, agirlik);
    kayit += std::make_unique<Sinav>(std::move(ad), agirlik, hamPuan);
}

void NotDefteri::odevNotuEkle(const std::string& ogrenciNo, const std::string& dersKodu,
                               std::string ad, double agirlik, double hamPuan, int gecikmeGun) {
    DersKaydi& kayit = kaydiGetirVeyaFirlat(ogrenciNo, dersKodu);
    puaniDogrula(hamPuan);
    if (gecikmeGun < 0) {
        throw NotDefteriHatasi("Gecikme günü negatif olamaz.");
    }
    agirlikDogrula(kayit, agirlik);
    kayit += std::make_unique<Odev>(std::move(ad), agirlik, hamPuan, gecikmeGun);
}

void NotDefteri::projeNotuEkle(const std::string& ogrenciNo, const std::string& dersKodu,
                                std::string ad, double agirlik, double raporPuani, double sunumPuani) {
    DersKaydi& kayit = kaydiGetirVeyaFirlat(ogrenciNo, dersKodu);
    puaniDogrula(raporPuani);
    puaniDogrula(sunumPuani);
    agirlikDogrula(kayit, agirlik);
    kayit += std::make_unique<Proje>(std::move(ad), agirlik, raporPuani, sunumPuani);
}

const Karne* NotDefteri::karneBul(const std::string& ogrenciNo) const {
    for (const auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

Karne* NotDefteri::karneBul(const std::string& ogrenciNo) {
    for (auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

DersRaporu NotDefteri::dersRaporu(const std::string& dersKodu) const {
    auto ders = dersBul(dersKodu);
    if (!ders) {
        throw NotDefteriHatasi("Ders bulunamadı: " + dersKodu);
    }

    DersRaporu rapor;
    rapor.dersKodu = ders->kod;
    rapor.dersAdi = ders->ad;

    std::vector<DersOgrenciSonucu> sonuclar;
    for (const auto& o : ogrenciler_) {
        const Karne* karne = karneBul(o.no());
        if (karne == nullptr) {
            continue;
        }
        const DersKaydi* kayit = karne->kayitBul(dersKodu);
        if (kayit == nullptr) {
            continue;
        }
        const double ort = kayit->ortalama();
        const std::string harf = kayit->harf();
        sonuclar.push_back(DersOgrenciSonucu{o.no(), o.ad() + " " + o.soyad(), ort, harf});
        rapor.harfHistogrami[harf] += 1;
    }

    rapor.ogrenciSayisi = sonuclar.size();
    if (sonuclar.empty()) {
        return rapor;
    }

    const double toplam = topla(sonuclar, 0.0, [](double birikim, const DersOgrenciSonucu& s) {
        return birikim + s.ortalama;
    });
    rapor.ortalama = ikiOndalikYuvarla(toplam / static_cast<double>(sonuclar.size()));

    sirala(sonuclar, [](const DersOgrenciSonucu& sol, const DersOgrenciSonucu& sag) {
        if (sol.ortalama != sag.ortalama) {
            return sol.ortalama > sag.ortalama;
        }
        return sol.ogrenciNo < sag.ogrenciNo;
    });

    rapor.enYuksek = sonuclar.front().ortalama;
    rapor.enDusuk = sonuclar.back().ortalama;
    rapor.kalanlar = filtrele(sonuclar, [](const DersOgrenciSonucu& s) {
        return s.harf == "FF";
    });
    rapor.siraliSonuclar = std::move(sonuclar);
    return rapor;
}

std::vector<std::pair<double, std::string>> NotDefteri::onurListesi(std::size_t kisiSayisi) const {
    if (kisiSayisi == 0) {
        return {};
    }

    Obek<std::pair<double, std::string>> obek;
    for (const auto& o : ogrenciler_) {
        const Karne* karne = karneBul(o.no());
        if (karne == nullptr || karne->toplamKredi() == 0) {
            continue;
        }
        obek.ekle({karne->gano(), o.no()});
    }

    std::vector<std::pair<double, std::string>> sonuc;
    while (!obek.bosMu() && sonuc.size() < kisiSayisi) {
        sonuc.push_back(obek.tepe());
        obek.cikar();
    }
    return sonuc;
}

void NotDefteri::ornekVeriEkle() {
    auto yg = dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    auto mat = dersEkle("MAT1001", "Matematik I", 4);

    if (ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"))) {
        derseKaydet("202612345", yg);
        sinavNotuEkle("202612345", yg->kod, "Ara Sınav", 40.0, 78.0);
        odevNotuEkle("202612345", yg->kod, "Lab Ödevleri", 20.0, 90.0, 1);
        projeNotuEkle("202612345", yg->kod, "Dönem Projesi", 40.0, 85.0, 90.0);
    }

    if (ogrenciEkle(Ogrenci("202612346", "Mehmet", "Demir"))) {
        derseKaydet("202612346", yg);
        sinavNotuEkle("202612346", yg->kod, "Ara Sınav", 40.0, 92.0);
        odevNotuEkle("202612346", yg->kod, "Lab Ödevleri", 20.0, 95.0, 0);
        projeNotuEkle("202612346", yg->kod, "Dönem Projesi", 40.0, 90.0, 96.0);

        derseKaydet("202612346", mat);
        sinavNotuEkle("202612346", mat->kod, "Vize", 40.0, 88.0);
        sinavNotuEkle("202612346", mat->kod, "Final", 60.0, 92.0);
    }

    if (ogrenciEkle(Ogrenci("202612347", "Zeynep", "Kaya"))) {
        derseKaydet("202612347", yg);
        sinavNotuEkle("202612347", yg->kod, "Ara Sınav", 40.0, 42.0);
        odevNotuEkle("202612347", yg->kod, "Lab Ödevleri", 20.0, 50.0, 2);
        projeNotuEkle("202612347", yg->kod, "Dönem Projesi", 40.0, 45.0, 50.0);

        derseKaydet("202612347", mat);
        sinavNotuEkle("202612347", mat->kod, "Vize", 40.0, 70.0);
        sinavNotuEkle("202612347", mat->kod, "Final", 60.0, 78.0);
    }
}

namespace {

std::vector<std::string> alanlariAyir(const std::string& satir, char ayirici) {
    std::vector<std::string> alanlar;
    std::size_t baslangic = 0;
    while (true) {
        const std::size_t konum = satir.find(ayirici, baslangic);
        if (konum == std::string::npos) {
            alanlar.push_back(satir.substr(baslangic));
            break;
        }
        alanlar.push_back(satir.substr(baslangic, konum - baslangic));
        baslangic = konum + 1;
    }
    return alanlar;
}

int tamSayiCoz(const std::string& metin, const std::string& alanAdi) {
    std::istringstream iss(metin);
    int deger = 0;
    if (!(iss >> deger) || !(iss >> std::ws).eof()) {
        throw DosyaHatasi("Geçersiz tam sayı alanı (" + alanAdi + "): " + metin);
    }
    return deger;
}

double ondalikCoz(const std::string& metin, const std::string& alanAdi) {
    std::istringstream iss(metin);
    double deger = 0.0;
    if (!(iss >> deger) || !(iss >> std::ws).eof()) {
        throw DosyaHatasi("Geçersiz sayı alanı (" + alanAdi + "): " + metin);
    }
    return deger;
}

} // namespace

void NotDefteri::kaydet(std::ostream& os) const {
    for (const auto& o : ogrenciler_) {
        os << "OGRENCI;" << o.no() << ';' << o.ad() << ';' << o.soyad() << '\n';
    }
    for (const auto& d : dersler_) {
        os << "DERS;" << d->kod << ';' << d->ad << ';' << d->kredi << '\n';
    }
    for (const auto& karne : karneler_) {
        for (const auto& kayit : karne.kayitlar()) {
            const std::string& dersKodu = kayit.ders()->kod;
            os << "KAYIT;" << karne.ogrenciNo() << ';' << dersKodu << '\n';
            for (const auto& bilesen : kayit.bilesenler()) {
                os << bilesen->dosyaSatiri(karne.ogrenciNo(), dersKodu) << '\n';
            }
        }
    }
    if (!os) {
        throw DosyaHatasi("Akışa yazma sırasında hata oluştu.");
    }
}

void NotDefteri::yukle(std::istream& is) {
    NotDefteri gecici;
    std::string satir;
    int satirNo = 0;

    while (std::getline(is, satir)) {
        ++satirNo;
        if (satirNo == 1 && satir.size() >= 3 &&
            static_cast<unsigned char>(satir[0]) == 0xEFU &&
            static_cast<unsigned char>(satir[1]) == 0xBBU &&
            static_cast<unsigned char>(satir[2]) == 0xBFU) {
            satir.erase(0, 3);
        }
        if (!satir.empty() && satir.back() == '\r') {
            satir.pop_back();
        }
        if (satir.empty()) {
            continue;
        }

        const auto alanlar = alanlariAyir(satir, ';');
        const std::string& etiket = alanlar[0];

        if (etiket == "OGRENCI") {
            if (alanlar.size() != 4) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": OGRENCI alanı sayısı geçersiz.");
            }
            if (!gecici.ogrenciEkle(Ogrenci(alanlar[1], alanlar[2], alanlar[3]))) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": Geçersiz veya mükerrer öğrenci.");
            }
        } else if (etiket == "DERS") {
            if (alanlar.size() != 4) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": DERS alanı sayısı geçersiz.");
            }
            const int kredi = tamSayiCoz(alanlar[3], "kredi");
            if (!gecici.dersEkle(alanlar[1], alanlar[2], kredi)) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": Geçersiz ders tanımı.");
            }
        } else if (etiket == "KAYIT") {
            if (alanlar.size() != 3) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": KAYIT alanı sayısı geçersiz.");
            }
            gecici.derseKaydet(alanlar[1], alanlar[2]);
        } else if (etiket == "SINAV") {
            if (alanlar.size() != 6) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": SINAV alanı sayısı geçersiz.");
            }
            const double agirlik = ondalikCoz(alanlar[4], "agirlik");
            const double ham = ondalikCoz(alanlar[5], "ham");
            gecici.sinavNotuEkle(alanlar[1], alanlar[2], alanlar[3], agirlik, ham);
        } else if (etiket == "ODEV") {
            if (alanlar.size() != 7) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": ODEV alanı sayısı geçersiz.");
            }
            const double agirlik = ondalikCoz(alanlar[4], "agirlik");
            const double ham = ondalikCoz(alanlar[5], "ham");
            const int gecikme = tamSayiCoz(alanlar[6], "gecikme");
            gecici.odevNotuEkle(alanlar[1], alanlar[2], alanlar[3], agirlik, ham, gecikme);
        } else if (etiket == "PROJE") {
            if (alanlar.size() != 7) {
                throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": PROJE alanı sayısı geçersiz.");
            }
            const double agirlik = ondalikCoz(alanlar[4], "agirlik");
            const double rapor = ondalikCoz(alanlar[5], "rapor");
            const double sunum = ondalikCoz(alanlar[6], "sunum");
            gecici.projeNotuEkle(alanlar[1], alanlar[2], alanlar[3], agirlik, rapor, sunum);
        } else {
            throw DosyaHatasi("Satır " + std::to_string(satirNo) + ": Tanınmayan tür etiketi (" + etiket + ").");
        }
    }

    ogrenciler_ = std::move(gecici.ogrenciler_);
    ogrenciIndeksi_ = std::move(gecici.ogrenciIndeksi_);
    dersler_ = std::move(gecici.dersler_);
    karneler_ = std::move(gecici.karneler_);
}

void NotDefteri::dosyayaKaydet(const std::string& dosyaYolu) const {
    std::ofstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        throw DosyaHatasi("Dosya yazmak için açılamadı: " + dosyaYolu);
    }
    kaydet(dosya);
}

void NotDefteri::dosyadanYukle(const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        throw DosyaHatasi("Dosya okumak için açılamadı: " + dosyaYolu);
    }
    yukle(dosya);
}

} // namespace okul
