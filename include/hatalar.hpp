#ifndef OKUL_HATALAR_HPP
#define OKUL_HATALAR_HPP

#include <stdexcept>
#include <string>

namespace okul {

class NotDefteriHatasi : public std::runtime_error {
public:
    explicit NotDefteriHatasi(const std::string& mesaj);
};

class GecersizNot : public NotDefteriHatasi {
public:
    explicit GecersizNot(double puan);

    double puan() const { return puan_; }

private:
    double puan_;
};

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(std::string ogrenciNo);

    const std::string& ogrenciNo() const { return ogrenciNo_; }

private:
    std::string ogrenciNo_;
};

class AgirlikHatasi : public NotDefteriHatasi {
public:
    AgirlikHatasi(std::string dersKodu, double toplam);

    const std::string& dersKodu() const { return dersKodu_; }
    double toplam() const { return toplam_; }

private:
    std::string dersKodu_;
    double toplam_;
};

class DosyaHatasi : public NotDefteriHatasi {
public:
    explicit DosyaHatasi(const std::string& mesaj);
};

} // namespace okul

#endif // OKUL_HATALAR_HPP
