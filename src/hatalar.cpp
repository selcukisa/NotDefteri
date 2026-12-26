#include "hatalar.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace okul {

NotDefteriHatasi::NotDefteriHatasi(const std::string& mesaj)
    : std::runtime_error(mesaj) {}

GecersizNot::GecersizNot(double puan)
    : NotDefteriHatasi([puan]() {
          std::ostringstream oss;
          oss << "Geçersiz not değeri (0-100 aralığında olmalı): "
              << std::fixed << std::setprecision(1) << puan;
          return oss.str();
      }()),
      puan_(puan) {}

OgrenciBulunamadi::OgrenciBulunamadi(std::string ogrenciNo)
    : NotDefteriHatasi("Öğrenci bulunamadı: " + ogrenciNo),
      ogrenciNo_(std::move(ogrenciNo)) {}

AgirlikHatasi::AgirlikHatasi(std::string dersKodu, double toplam)
    : NotDefteriHatasi([&dersKodu, toplam]() {
          std::ostringstream oss;
          oss << "Ağırlık hatası (" << dersKodu << "): toplam %"
              << std::fixed << std::setprecision(1) << toplam
              << " (100'ü aşamaz).";
          return oss.str();
      }()),
      dersKodu_(std::move(dersKodu)),
      toplam_(toplam) {}

DosyaHatasi::DosyaHatasi(const std::string& mesaj)
    : NotDefteriHatasi("Dosya hatası: " + mesaj) {}

} // namespace okul
