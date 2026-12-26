#include "karne.hpp"
#include "harf_notu.hpp"

#include <utility>

namespace okul {

Karne::Karne(std::string ogrenciNo)
    : ogrenciNo_(std::move(ogrenciNo)) {}

DersKaydi& Karne::kayitEkle(std::shared_ptr<const DersTanimi> ders) {
    if (DersKaydi* mevcut = kayitBul(ders->kod)) {
        return *mevcut;
    }
    kayitlar_.emplace_back(std::move(ders));
    return kayitlar_.back();
}

DersKaydi* Karne::kayitBul(const std::string& dersKodu) {
    for (auto& kayit : kayitlar_) {
        if (kayit.ders() && kayit.ders()->kod == dersKodu) {
            return &kayit;
        }
    }
    return nullptr;
}

const DersKaydi* Karne::kayitBul(const std::string& dersKodu) const {
    for (const auto& kayit : kayitlar_) {
        if (kayit.ders() && kayit.ders()->kod == dersKodu) {
            return &kayit;
        }
    }
    return nullptr;
}

int Karne::toplamKredi() const {
    int toplam = 0;
    for (const auto& kayit : kayitlar_) {
        if (kayit.ders()) {
            toplam += kayit.ders()->kredi;
        }
    }
    return toplam;
}

double Karne::gano() const {
    double agirlikliToplam = 0.0;
    int krediToplami = 0;

    for (const auto& kayit : kayitlar_) {
        if (!kayit.ders()) {
            continue;
        }
        const int kredi = kayit.ders()->kredi;
        agirlikliToplam += harfKatsayisi(kayit.harf()) * kredi;
        krediToplami += kredi;
    }

    if (krediToplami == 0) {
        return 0.0;
    }
    return ikiOndalikYuvarla(agirlikliToplam / static_cast<double>(krediToplami));
}

} // namespace okul
