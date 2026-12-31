#pragma once
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace okul {

    template<typename K, typename V>
    class HashTablosu {
    public:
        HashTablosu() : kovalar_(8) {}

        void ekle(const K& anahtar, const V& deger) {
            if (boyut_ >= kovalar_.size()) buyut();
            kovalar_[kova(anahtar)].push_back({anahtar, deger});
            ++boyut_;
        }

        const V* bul(const K& anahtar) const {
            for (const auto& cift : kovalar_[kova(anahtar)]) {
                if (cift.first == anahtar) return &cift.second;
            }
            return nullptr;
        }

        std::size_t boyut() const { return boyut_; }

    private:
        std::size_t kova(const K& anahtar) const {
            return std::hash<K>{}(anahtar) % kovalar_.size();
        }

        void buyut() {
            std::vector<std::vector<std::pair<K, V>>> eski = std::move(kovalar_);
            kovalar_ = std::vector<std::vector<std::pair<K, V>>>(eski.size() * 2);
            for (const auto& k : eski) {
                for (const auto& cift : k) {
                    kovalar_[kova(cift.first)].push_back(cift);
                }
            }
        }

        std::vector<std::vector<std::pair<K, V>>> kovalar_;
        std::size_t boyut_ = 0;
    };

}