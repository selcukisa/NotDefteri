#include "proje.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <utility>

namespace okul {

Proje::Proje(std::string ad, double agirlik, double raporPuani, double sunumPuani)
    : Degerlendirme(std::move(ad), agirlik),
      raporPuani_(std::clamp(raporPuani, 0.0, 100.0)),
      sunumPuani_(std::clamp(sunumPuani, 0.0, 100.0)) {}

double Proje::puan() const {
    return 0.40 * raporPuani_ + 0.60 * sunumPuani_;
}

std::string Proje::tur() const {
    return "Proje";
}

std::string Proje::detay() const {
    std::ostringstream oss;
    oss << "(rapor " << std::fixed << std::setprecision(0) << raporPuani_
        << ", sunum " << sunumPuani_ << ')';
    return oss.str();
}

std::string Proje::dosyaSatiri(const std::string& ogrenciNo, const std::string& dersKodu) const {
    std::ostringstream oss;
    oss << "PROJE;" << ogrenciNo << ';' << dersKodu << ';' << ad_ << ';'
        << agirlik_ << ';' << raporPuani_ << ';' << sunumPuani_;
    return oss.str();
}

} // namespace okul
