#ifndef OKUL_PROJE_HPP
#define OKUL_PROJE_HPP

#include "degerlendirme.hpp"

#include <string>

namespace okul {

class Proje : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double raporPuani, double sunumPuani);

    double puan() const override;
    std::string tur() const override;
    std::string detay() const override;
    std::string dosyaSatiri(const std::string& ogrenciNo, const std::string& dersKodu) const override;

    double raporPuani() const { return raporPuani_; }
    double sunumPuani() const { return sunumPuani_; }

private:
    double raporPuani_;
    double sunumPuani_;
};

} // namespace okul

#endif // OKUL_PROJE_HPP
