#ifndef OKUL_OBEK_HPP
#define OKUL_OBEK_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace okul {

template <typename T>
struct VarsayilanKucuktur {
    bool operator()(const T& sol, const T& sag) const {
        return sol < sag;
    }
};

template <typename T, typename Karsilastirici = VarsayilanKucuktur<T>>
class Obek {
public:
    using const_iterator = typename std::vector<T>::const_iterator;

    Obek() = default;
    explicit Obek(Karsilastirici karsilastirici)
        : kucukMu_(std::move(karsilastirici)) {}

    void ekle(const T& deger) {
        elemanlar_.push_back(deger);
        yukariTasi(elemanlar_.size() - 1);
    }

    void cikar() {
        if (elemanlar_.empty()) {
            return;
        }
        elemanlar_.front() = std::move(elemanlar_.back());
        elemanlar_.pop_back();
        if (!elemanlar_.empty()) {
            asagiTasi(0);
        }
    }

    const T& tepe() const {
        if (elemanlar_.empty()) {
            throw std::out_of_range("Boş öbeğin tepesi okunamaz.");
        }
        return elemanlar_.front();
    }

    bool bosMu() const { return elemanlar_.empty(); }
    std::size_t boyut() const { return elemanlar_.size(); }

    const_iterator begin() const { return elemanlar_.cbegin(); }
    const_iterator end() const { return elemanlar_.cend(); }

private:
    void yukariTasi(std::size_t indis) {
        while (indis > 0) {
            const std::size_t ebeveyn = (indis - 1) / 2;
            if (!kucukMu_(elemanlar_[ebeveyn], elemanlar_[indis])) {
                break;
            }
            std::swap(elemanlar_[ebeveyn], elemanlar_[indis]);
            indis = ebeveyn;
        }
    }

    void asagiTasi(std::size_t indis) {
        const std::size_t n = elemanlar_.size();
        while (true) {
            const std::size_t sol = 2 * indis + 1;
            const std::size_t sag = 2 * indis + 2;
            std::size_t enBuyuk = indis;

            if (sol < n && kucukMu_(elemanlar_[enBuyuk], elemanlar_[sol])) {
                enBuyuk = sol;
            }
            if (sag < n && kucukMu_(elemanlar_[enBuyuk], elemanlar_[sag])) {
                enBuyuk = sag;
            }
            if (enBuyuk == indis) {
                break;
            }
            std::swap(elemanlar_[indis], elemanlar_[enBuyuk]);
            indis = enBuyuk;
        }
    }

    std::vector<T> elemanlar_;
    Karsilastirici kucukMu_{};
};

} // namespace okul

#endif // OKUL_OBEK_HPP
