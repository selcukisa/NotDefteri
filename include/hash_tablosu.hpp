#ifndef OKUL_HASH_TABLOSU_HPP
#define OKUL_HASH_TABLOSU_HPP

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace okul {

template <typename Anahtar>
struct HashHesaplayici;

template <>
struct HashHesaplayici<std::string> {
    std::size_t operator()(const std::string& anahtar) const {
        std::uint64_t karmasa = 14695981039346656037ULL;
        for (char c : anahtar) {
            karmasa ^= static_cast<std::uint64_t>(static_cast<unsigned char>(c));
            karmasa *= 1099511628211ULL;
        }
        return static_cast<std::size_t>(karmasa);
    }
};

template <std::integral TamSayi>
struct HashHesaplayici<TamSayi> {
    std::size_t operator()(TamSayi deger) const {
        std::uint64_t x = static_cast<std::uint64_t>(deger);
        x = (x ^ (x >> 30U)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27U)) * 0x94d049bb133111ebULL;
        x = x ^ (x >> 31U);
        return static_cast<std::size_t>(x);
    }
};

template <typename Anahtar, typename Deger, typename Hash = HashHesaplayici<Anahtar>>
class HashTablosu {
    struct Dugum {
        Anahtar anahtar;
        Deger deger;
        std::unique_ptr<Dugum> sonraki;

        Dugum(const Anahtar& a, const Deger& d, std::unique_ptr<Dugum> s = nullptr)
            : anahtar(a), deger(d), sonraki(std::move(s)) {}
    };

public:
    explicit HashTablosu(std::size_t baslangicKovaSayisi = 16)
        : kovalar_(baslangicKovaSayisi == 0 ? 16 : baslangicKovaSayisi),
          boyut_(0) {}

    HashTablosu(HashTablosu&& diger) noexcept
        : kovalar_(std::move(diger.kovalar_)),
          boyut_(diger.boyut_),
          hashleyici_(std::move(diger.hashleyici_)) {
        diger.boyut_ = 0;
    }

    HashTablosu& operator=(HashTablosu&& diger) noexcept {
        if (this != &diger) {
            kovalar_ = std::move(diger.kovalar_);
            boyut_ = diger.boyut_;
            hashleyici_ = std::move(diger.hashleyici_);
            diger.boyut_ = 0;
        }
        return *this;
    }

    void ekle(const Anahtar& anahtar, const Deger& deger) {
        if (kovalar_.empty()) {
            kovalar_.resize(16);
        }

        const std::size_t indis = kovaIndisi(anahtar, kovalar_.size());
        for (Dugum* mevcut = kovalar_[indis].get(); mevcut != nullptr; mevcut = mevcut->sonraki.get()) {
            if (mevcut->anahtar == anahtar) {
                mevcut->deger = deger;
                return;
            }
        }

        if ((boyut_ + 1) * 4 > kovalar_.size() * 3) {
            yenidenBoyutlandir(kovalar_.size() * 2);
        }

        const std::size_t yeniIndis = kovaIndisi(anahtar, kovalar_.size());
        kovalar_[yeniIndis] = std::make_unique<Dugum>(anahtar, deger, std::move(kovalar_[yeniIndis]));
        ++boyut_;
    }

    Deger* ara(const Anahtar& anahtar) {
        if (kovalar_.empty()) {
            return nullptr;
        }
        const std::size_t indis = kovaIndisi(anahtar, kovalar_.size());
        for (Dugum* d = kovalar_[indis].get(); d != nullptr; d = d->sonraki.get()) {
            if (d->anahtar == anahtar) {
                return &(d->deger);
            }
        }
        return nullptr;
    }

    const Deger* ara(const Anahtar& anahtar) const {
        if (kovalar_.empty()) {
            return nullptr;
        }
        const std::size_t indis = kovaIndisi(anahtar, kovalar_.size());
        for (const Dugum* d = kovalar_[indis].get(); d != nullptr; d = d->sonraki.get()) {
            if (d->anahtar == anahtar) {
                return &(d->deger);
            }
        }
        return nullptr;
    }

    bool iceriyorMu(const Anahtar& anahtar) const {
        return ara(anahtar) != nullptr;
    }

    void temizle() {
        for (auto& kova : kovalar_) {
            kova.reset();
        }
        boyut_ = 0;
    }

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }
    std::size_t kovaSayisi() const { return kovalar_.size(); }

private:
    std::size_t kovaIndisi(const Anahtar& anahtar, std::size_t tabloBoyutu) const {
        return hashleyici_(anahtar) % tabloBoyutu;
    }

    void yenidenBoyutlandir(std::size_t yeniKovaSayisi) {
        std::vector<std::unique_ptr<Dugum>> yeniKovalar(yeniKovaSayisi);
        for (auto& kova : kovalar_) {
            while (kova != nullptr) {
                std::unique_ptr<Dugum> tasinan = std::move(kova);
                kova = std::move(tasinan->sonraki);
                const std::size_t yeniIndis = kovaIndisi(tasinan->anahtar, yeniKovaSayisi);
                tasinan->sonraki = std::move(yeniKovalar[yeniIndis]);
                yeniKovalar[yeniIndis] = std::move(tasinan);
            }
        }
        kovalar_ = std::move(yeniKovalar);
    }

    std::vector<std::unique_ptr<Dugum>> kovalar_;
    std::size_t boyut_;
    Hash hashleyici_{};
};

} // namespace okul

#endif // OKUL_HASH_TABLOSU_HPP
