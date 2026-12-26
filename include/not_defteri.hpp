#ifndef OKUL_NOT_DEFTERI_HPP
#define OKUL_NOT_DEFTERI_HPP

#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "hash_tablosu.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

#include <cstddef>
#include <iosfwd>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace okul {

struct DersOgrenciSonucu {
    std::string ogrenciNo;
    std::string adSoyad;
    double ortalama = 0.0;
    std::string harf;
};

struct DersRaporu {
    std::string dersKodu;
    std::string dersAdi;
    std::size_t ogrenciSayisi = 0;
    double ortalama = 0.0;
    double enYuksek = 0.0;
    double enDusuk = 0.0;
    std::vector<DersOgrenciSonucu> siraliSonuclar;
    std::vector<DersOgrenciSonucu> kalanlar;
    std::map<std::string, int> harfHistogrami;
};

class NotDefteri {
public:
    NotDefteri() = default;

    bool ogrenciEkle(const Ogrenci& ogrenci);
    const Ogrenci* ogrenciBul(const std::string& no) const;
    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
    std::size_t ogrenciSayisi() const { return ogrenciler_.boyut(); }

    std::shared_ptr<const DersTanimi> dersEkle(std::string kod, std::string ad, int kredi);
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const { return dersler_; }

    DersKaydi& derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu);
    DersKaydi& derseKaydet(const std::string& ogrenciNo, std::shared_ptr<const DersTanimi> ders);

    void sinavNotuEkle(const std::string& ogrenciNo, const std::string& dersKodu,
                       std::string ad, double agirlik, double hamPuan);
    void odevNotuEkle(const std::string& ogrenciNo, const std::string& dersKodu,
                      std::string ad, double agirlik, double hamPuan, int gecikmeGun);
    void projeNotuEkle(const std::string& ogrenciNo, const std::string& dersKodu,
                       std::string ad, double agirlik, double raporPuani, double sunumPuani);

    const Karne* karneBul(const std::string& ogrenciNo) const;
    Karne* karneBul(const std::string& ogrenciNo);

    DersRaporu dersRaporu(const std::string& dersKodu) const;
    std::vector<std::pair<double, std::string>> onurListesi(std::size_t kisiSayisi) const;

    void ornekVeriEkle();

    void kaydet(std::ostream& os) const;
    void yukle(std::istream& is);
    void dosyayaKaydet(const std::string& dosyaYolu) const;
    void dosyadanYukle(const std::string& dosyaYolu);

private:
    DersKaydi& kaydiGetirVeyaFirlat(const std::string& ogrenciNo, const std::string& dersKodu);
    static void puaniDogrula(double puan);
    static void agirlikDogrula(const DersKaydi& kayit, double yeniAgirlik);

    Liste<Ogrenci> ogrenciler_;
    HashTablosu<std::string, const Ogrenci*> ogrenciIndeksi_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::vector<Karne> karneler_;
};

} // namespace okul

#endif // OKUL_NOT_DEFTERI_HPP
