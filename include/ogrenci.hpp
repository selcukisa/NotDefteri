#ifndef OKUL_OGRENCI_HPP
#define OKUL_OGRENCI_HPP

#include <compare>
#include <iosfwd>
#include <string>

namespace okul {

class Ogrenci {
public:
    Ogrenci(std::string no, std::string ad, std::string soyad);

    const std::string& no() const { return no_; }
    const std::string& ad() const { return ad_; }
    const std::string& soyad() const { return soyad_; }

    bool gecerliMi() const;

    bool operator==(const Ogrenci& diger) const { return no_ == diger.no_; }
    auto operator<=>(const Ogrenci& diger) const { return no_ <=> diger.no_; }

    friend std::ostream& operator<<(std::ostream& os, const Ogrenci& o);

private:
    std::string no_;
    std::string ad_;
    std::string soyad_;
};

} // namespace okul

#endif // OKUL_OGRENCI_HPP
