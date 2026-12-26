#ifndef OKUL_ALGORITMALAR_HPP
#define OKUL_ALGORITMALAR_HPP

#include <type_traits>
#include <utility>
#include <vector>

namespace okul {

template <typename Yineleyici, typename Kosul>
auto filtrele(Yineleyici ilk, Yineleyici son, Kosul kosul) {
    using ElemanTipi = std::decay_t<decltype(*ilk)>;
    std::vector<ElemanTipi> sonuc;
    for (; ilk != son; ++ilk) {
        if (kosul(*ilk)) {
            sonuc.push_back(*ilk);
        }
    }
    return sonuc;
}

template <typename Kap, typename Kosul>
auto filtrele(const Kap& kap, Kosul kosul) {
    return filtrele(kap.begin(), kap.end(), kosul);
}

template <typename Yineleyici, typename Deger, typename Islem>
Deger topla(Yineleyici ilk, Yineleyici son, Deger baslangic, Islem islem) {
    for (; ilk != son; ++ilk) {
        baslangic = islem(baslangic, *ilk);
    }
    return baslangic;
}

template <typename Kap, typename Deger, typename Islem>
Deger topla(const Kap& kap, Deger baslangic, Islem islem) {
    return topla(kap.begin(), kap.end(), baslangic, islem);
}

template <typename RastgeleYineleyici, typename Karsilastirici>
void sirala(RastgeleYineleyici ilk, RastgeleYineleyici son, Karsilastirici onceGelirMi) {
    if (ilk == son) {
        return;
    }
    for (auto it = ilk + 1; it != son; ++it) {
        auto tasinan = std::move(*it);
        auto j = it;
        while (j != ilk && onceGelirMi(tasinan, *(j - 1))) {
            *j = std::move(*(j - 1));
            --j;
        }
        *j = std::move(tasinan);
    }
}

template <typename RastgeleYineleyici>
void sirala(RastgeleYineleyici ilk, RastgeleYineleyici son) {
    using ElemanTipi = std::decay_t<decltype(*ilk)>;
    sirala(ilk, son, [](const ElemanTipi& sol, const ElemanTipi& sag) {
        return sol < sag;
    });
}

template <typename T, typename Karsilastirici>
void sirala(std::vector<T>& dizi, Karsilastirici onceGelirMi) {
    sirala(dizi.begin(), dizi.end(), onceGelirMi);
}

template <typename T>
void sirala(std::vector<T>& dizi) {
    sirala(dizi.begin(), dizi.end());
}

} // namespace okul

#endif // OKUL_ALGORITMALAR_HPP
