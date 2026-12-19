#pragma once
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

// 競プロの文字列比較用。衝突の可能性あり。区間は [l,r)。
class RollingHash {
    using U = std::uint64_t;
    struct Entry { U hash = 0, power = 1; };
    static constexpr U mod[2] = {1000000007, 1000000009};
    static constexpr U base[2] = {911382323, 972663749};
    std::vector<std::array<Entry, 2>> pref;
public:
    explicit RollingHash(std::string_view s = {}) { init(s); }
    void init(std::string_view s) {
        pref.resize(s.size()+1);
        for (std::size_t i = 0; i < s.size(); ++i) {
            U c = static_cast<unsigned char>(s[i]) + 1;
            for (int j = 0; j < 2; ++j) {
                auto a = pref[i][j];
                pref[i+1][j] = {(a.hash * base[j] + c) % mod[j],
                                a.power * base[j] % mod[j]};
            }
        }
    }
    U get_hash(std::size_t l, std::size_t r) const {
        assert(l <= r && r < pref.size());
        U result = 0;
        for (int j = 0; j < 2; ++j) {
            U cut = pref[l][j].hash * pref[r-l][j].power % mod[j];
            U part = (pref[r][j].hash + mod[j] - cut) % mod[j];
            result = (result << 32) | part;
        }
        return result;
    }
};
