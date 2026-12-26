#ifndef OKUL_SINAV_HPP
#define OKUL_SINAV_HPP

#include "degerlendirme.hpp"

#include <string>

namespace okul {

class Sinav : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double hamPuan);

    double puan() const override;
    std::string tur() const override;
    std::string dosyaSatiri(const std::string& ogrenciNo, const std::string& dersKodu) const override;

    double hamPuan() const { return hamPuan_; }

private:
    double hamPuan_;
};

} // namespace okul

#endif // OKUL_SINAV_HPP
