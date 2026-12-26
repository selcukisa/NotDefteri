#include "harf_notu.hpp"

#include <cmath>

namespace okul {

double ikiOndalikYuvarla(double deger) {
    return std::round(deger * 100.0) / 100.0;
}

std::string harfNotu(double ortalama) {
    struct Esik {
        double alt;
        const char* harf;
    };
    static const Esik tablo[] = {
        {90.0, "AA"},
        {85.0, "BA"},
        {80.0, "BB"},
        {75.0, "CB"},
        {70.0, "CC"},
        {65.0, "DC"},
        {60.0, "DD"},
        {50.0, "FD"}
    };

    const double yuvarli = ikiOndalikYuvarla(ortalama);
    for (const auto& e : tablo) {
        if (yuvarli >= e.alt) {
            return e.harf;
        }
    }
    return "FF";
}

double harfKatsayisi(const std::string& harf) {
    if (harf == "AA") return 4.0;
    if (harf == "BA") return 3.5;
    if (harf == "BB") return 3.0;
    if (harf == "CB") return 2.5;
    if (harf == "CC") return 2.0;
    if (harf == "DC") return 1.5;
    if (harf == "DD") return 1.0;
    if (harf == "FD") return 0.5;
    return 0.0;
}

} // namespace okul
