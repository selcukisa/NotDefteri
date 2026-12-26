#include "ders_tanimi.hpp"

#include <cctype>
#include <ostream>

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

} // namespace

bool DersTanimi::gecerliMi() const {
    return bosDegilMi(kod) && bosDegilMi(ad) && kredi > 0;
}

std::ostream& operator<<(std::ostream& os, const DersTanimi& ders) {
    os << ders.kod << "  " << ders.ad << " (" << ders.kredi << " kredi)";
    return os;
}

} // namespace okul
