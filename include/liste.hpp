#pragma once
#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

    template<typename T>
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum<T>> sonraki;
    };

    template<typename T>
    class ListeYineleyici {
    public:
        explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}

        T& operator*() const { return dugum_->deger; }
        ListeYineleyici& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }
        bool operator!=(const ListeYineleyici& d) const { return dugum_ != d.dugum_; }

    private:
        Dugum<T>* dugum_;
    };

    template<typename T>
    class ListeConstYineleyici {
    public:
        explicit ListeConstYineleyici(const Dugum<T>* dugum) : dugum_(dugum) {}

        const T& operator*() const { return dugum_->deger; }
        ListeConstYineleyici& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }
        bool operator!=(const ListeConstYineleyici& d) const { return dugum_ != d.dugum_; }

    private:
        const Dugum<T>* dugum_;
    };

    template<typename T>
    class Liste {
    public:
        Liste() = default;
        Liste(const Liste&) = delete;
        Liste& operator=(const Liste&) = delete;

        void ekleSona(const T& deger) {
            std::unique_ptr<Dugum<T>> yeni(new Dugum<T>{deger, nullptr});
            Dugum<T>* ham = yeni.get();
            if (son_ == nullptr) {
                bas_ = std::move(yeni);
            } else {
                son_->sonraki = std::move(yeni);
            }
            son_ = ham;
            ++boyut_;
        }

        std::size_t boyut() const { return boyut_; }
        bool bosMu() const { return boyut_ == 0; }

        ListeYineleyici<T> begin() { return ListeYineleyici<T>(bas_.get()); }
        ListeYineleyici<T> end() { return ListeYineleyici<T>(nullptr); }
        ListeConstYineleyici<T> begin() const { return ListeConstYineleyici<T>(bas_.get()); }
        ListeConstYineleyici<T> end() const { return ListeConstYineleyici<T>(nullptr); }

    private:
        std::unique_ptr<Dugum<T>> bas_;
        Dugum<T>* son_ = nullptr;
        std::size_t boyut_ = 0;
    };

}