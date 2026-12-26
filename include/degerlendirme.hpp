#ifndef OKUL_DEGERLENDIRME_HPP
#define OKUL_DEGERLENDIRME_HPP

#include <iosfwd>
#include <string>

namespace okul {

class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;

    virtual double puan() const = 0;
    virtual std::string tur() const = 0;
    virtual std::string detay() const { return ""; }
    virtual std::string dosyaSatiri(const std::string& ogrenciNo, const std::string& dersKodu) const = 0;

    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }

protected:
    std::string ad_;
    double agirlik_;
};

std::ostream& operator<<(std::ostream& os, const Degerlendirme& d);

} // namespace okul

#endif // OKUL_DEGERLENDIRME_HPP
