#include "ogrenci.hpp"

#include <cctype>
#include <ostream>
#include <utility>

namespace okul {

namespace {

bool bosDegilMi(const std::string& metin) {
    for (char c : metin) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return true;
        }
    }
    return false;
}

bool dokuzHaneliRakamMi(const std::string& no) {
    if (no.size() != 9) {
        return false;
    }
    for (char c : no) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

} // namespace

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
    : no_(std::move(no)),
      ad_(std::move(ad)),
      soyad_(std::move(soyad)) {}

bool Ogrenci::gecerliMi() const {
    return dokuzHaneliRakamMi(no_) && bosDegilMi(ad_) && bosDegilMi(soyad_);
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    os << o.ad_ << ' ' << o.soyad_ << " (" << o.no_ << ')';
    return os;
}

} // namespace okul
