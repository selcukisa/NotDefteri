#include "odev.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <utility>

namespace okul {

Odev::Odev(std::string ad, double agirlik, double hamPuan, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      hamPuan_(std::clamp(hamPuan, 0.0, 100.0)),
      gecikmeGun_(gecikmeGun < 0 ? 0 : gecikmeGun) {}

double Odev::puan() const {
    const double hesaplanan = hamPuan_ - 10.0 * gecikmeGun_;
    return hesaplanan < 0.0 ? 0.0 : hesaplanan;
}

std::string Odev::tur() const {
    return "Ödev";
}

std::string Odev::detay() const {
    if (gecikmeGun_ <= 0) {
        return "";
    }
    std::ostringstream oss;
    oss << "(ham " << std::fixed << std::setprecision(0) << hamPuan_
        << ", " << gecikmeGun_ << " gün gecikme)";
    return oss.str();
}

std::string Odev::dosyaSatiri(const std::string& ogrenciNo, const std::string& dersKodu) const {
    std::ostringstream oss;
    oss << "ODEV;" << ogrenciNo << ';' << dersKodu << ';' << ad_ << ';'
        << agirlik_ << ';' << hamPuan_ << ';' << gecikmeGun_;
    return oss.str();
}

} // namespace okul
