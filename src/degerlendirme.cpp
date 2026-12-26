#include "degerlendirme.hpp"

#include <iomanip>
#include <ostream>
#include <utility>

namespace okul {

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)),
      agirlik_(agirlik) {}

std::ostream& operator<<(std::ostream& os, const Degerlendirme& d) {
    const auto eskiBayraklar = os.flags();
    const auto eskiHassasiyet = os.precision();

    os << d.tur() << "  " << d.ad() << "  %" << std::fixed << std::setprecision(0)
       << d.agirlik() << "  " << std::setprecision(1) << d.puan();

    const std::string ek = d.detay();
    if (!ek.empty()) {
        os << ' ' << ek;
    }

    os.flags(eskiBayraklar);
    os.precision(eskiHassasiyet);
    return os;
}

} // namespace okul
