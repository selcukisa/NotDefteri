#ifndef OKUL_LISTE_HPP
#define OKUL_LISTE_HPP

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
struct Dugum {
    T deger;
    std::unique_ptr<Dugum<T>> sonraki;

    explicit Dugum(T d) : deger(std::move(d)), sonraki(nullptr) {}
};

template <typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->deger; }
    T* operator->() const { return &dugum_->deger; }

    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator==(const ListeYineleyici& diger) const { return dugum_ == diger.dugum_; }
    bool operator!=(const ListeYineleyici& diger) const { return dugum_ != diger.dugum_; }

private:
    Dugum<T>* dugum_;
};

template <typename T>
class ListeSabitYineleyici {
public:
    explicit ListeSabitYineleyici(const Dugum<T>* dugum) : dugum_(dugum) {}

    const T& operator*() const { return dugum_->deger; }
    const T* operator->() const { return &dugum_->deger; }

    ListeSabitYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator==(const ListeSabitYineleyici& diger) const { return dugum_ == diger.dugum_; }
    bool operator!=(const ListeSabitYineleyici& diger) const { return dugum_ != diger.dugum_; }

private:
    const Dugum<T>* dugum_;
};

template <typename T>
class Liste {
public:
    using iterator = ListeYineleyici<T>;
    using const_iterator = ListeSabitYineleyici<T>;

    Liste() = default;

    Liste(Liste&& diger) noexcept
        : bas_(std::move(diger.bas_)),
          son_(diger.son_),
          boyut_(diger.boyut_) {
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    Liste& operator=(Liste&& diger) noexcept {
        if (this != &diger) {
            bas_ = std::move(diger.bas_);
            son_ = diger.son_;
            boyut_ = diger.boyut_;
            diger.son_ = nullptr;
            diger.boyut_ = 0;
        }
        return *this;
    }

    T& ekleSona(T deger) {
        auto yeni = std::make_unique<Dugum<T>>(std::move(deger));
        Dugum<T>* ham = yeni.get();
        if (!bas_) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
        return son_->deger;
    }

    bool bosMu() const { return bas_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    void temizle() {
        bas_.reset();
        son_ = nullptr;
        boyut_ = 0;
    }

    iterator begin() { return iterator(bas_.get()); }
    iterator end() { return iterator(nullptr); }

    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;
    std::size_t boyut_ = 0;
};

} // namespace okul

#endif // OKUL_LISTE_HPP
