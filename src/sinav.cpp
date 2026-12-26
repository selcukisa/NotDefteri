#include "sinav.hpp"

#include <algorithm>
#include <sstream>
#include <utility>

namespace okul {

Sinav::Sinav(std::string ad, double agirlik, double hamPuan)
    : Degerlendirme(std::move(ad), agirlik),
      hamPuan_(std::clamp(hamPuan, 0.0, 100.0)) {}

double Sinav::puan() const {
    return hamPuan_;
}

std::string Sinav::tur() const {
    return "Sınav";
}

std::string Sinav::dosyaSatiri(const std::string& ogrenciNo, const std::string& dersKodu) const {
    std::ostringstream oss;
    oss << "SINAV;" << ogrenciNo << ';' << dersKodu << ';' << ad_ << ';'
        << agirlik_ << ';' << hamPuan_;
    return oss.str();
}

} // namespace okul
