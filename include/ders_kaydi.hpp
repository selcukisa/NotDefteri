#ifndef OKUL_DERS_KAYDI_HPP
#define OKUL_DERS_KAYDI_HPP

#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> degerlendirme);

    const std::shared_ptr<const DersTanimi>& ders() const { return ders_; }
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const { return bilesenler_; }

    double agirlikToplami() const;
    bool agirlikUygunMu() const;
    double ortalama() const;
    std::string harf() const;

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

} // namespace okul

#endif // OKUL_DERS_KAYDI_HPP
