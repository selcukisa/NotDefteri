#include "ders_kaydi.hpp"
#include "harf_notu.hpp"

#include <cmath>
#include <utility>

namespace okul {

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> degerlendirme) {
    if (degerlendirme != nullptr) {
        bilesenler_.push_back(std::move(degerlendirme));
    }
    return *this;
}

double DersKaydi::agirlikToplami() const {
    double toplam = 0.0;
    for (const auto& d : bilesenler_) {
        toplam += d->agirlik();
    }
    return ikiOndalikYuvarla(toplam);
}

bool DersKaydi::agirlikUygunMu() const {
    return std::abs(agirlikToplami() - 100.0) < 1e-6;
}

double DersKaydi::ortalama() const {
    double toplam = 0.0;
    for (const auto& d : bilesenler_) {
        toplam += d->puan() * d->agirlik() / 100.0;
    }
    return ikiOndalikYuvarla(toplam);
}

std::string DersKaydi::harf() const {
    return harfNotu(ortalama());
}

} // namespace okul
