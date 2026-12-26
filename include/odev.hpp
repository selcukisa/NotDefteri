#ifndef OKUL_ODEV_HPP
#define OKUL_ODEV_HPP

#include "degerlendirme.hpp"

#include <string>

namespace okul {

class Odev : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double hamPuan, int gecikmeGun);

    double puan() const override;
    std::string tur() const override;
    std::string detay() const override;
    std::string dosyaSatiri(const std::string& ogrenciNo, const std::string& dersKodu) const override;

    double hamPuan() const { return hamPuan_; }
    int gecikmeGun() const { return gecikmeGun_; }

private:
    double hamPuan_;
    int gecikmeGun_;
};

} // namespace okul

#endif // OKUL_ODEV_HPP
