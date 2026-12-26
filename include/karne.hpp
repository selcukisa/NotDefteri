#ifndef OKUL_KARNE_HPP
#define OKUL_KARNE_HPP

#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

class Karne {
public:
    explicit Karne(std::string ogrenciNo);

    const std::string& ogrenciNo() const { return ogrenciNo_; }
    const std::vector<DersKaydi>& kayitlar() const { return kayitlar_; }

    DersKaydi& kayitEkle(std::shared_ptr<const DersTanimi> ders);
    DersKaydi* kayitBul(const std::string& dersKodu);
    const DersKaydi* kayitBul(const std::string& dersKodu) const;

    int toplamKredi() const;
    double gano() const;

private:
    std::string ogrenciNo_;
    std::vector<DersKaydi> kayitlar_;
};

} // namespace okul

#endif // OKUL_KARNE_HPP
