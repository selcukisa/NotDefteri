#ifndef OKUL_DERS_TANIMI_HPP
#define OKUL_DERS_TANIMI_HPP

#include <iosfwd>
#include <string>

namespace okul {

struct DersTanimi {
    std::string kod;
    std::string ad;
    int kredi = 0;

    bool gecerliMi() const;
};

std::ostream& operator<<(std::ostream& os, const DersTanimi& ders);

} // namespace okul

#endif // OKUL_DERS_TANIMI_HPP
