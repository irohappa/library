#pragma once
#include <array>
#include <cassert>
#include <cstdint>
#include <string_view>
#include <vector>

// 文字は Base から連続する K 種類。重複挿入を許す。
template<int K = 26, int Base = 'a'>
class Trie {
    static_assert(K > 0 && Base >= 0 && Base + K <= 256);
    struct Node {
        std::array<int, K> child{}; // 0 は未作成
        int through = 0;
        std::vector<int> ids;
    };
    std::vector<Node> tree{1};

    int find(std::string_view s) const {
        int v = 0;
        for (unsigned char ch : s) {
            int i = ch - Base;
            if (i < 0 || i >= K) return -1;
            v = tree[v].child[i];
            if (!v) return -1;
        }
        return v;
    }
public:
    int count() const { return tree.front().through; }
    int size() const { return int(tree.size()); }
    void insert(std::string_view s, int id) {
        int v = 0;
        ++tree[v].through;
        for (unsigned char ch : s) {
            int i = ch - Base;
            assert(0 <= i && i < K);
            if (!tree[v].child[i]) {
                tree[v].child[i] = size();
                tree.emplace_back();
            }
            v = tree[v].child[i];
            ++tree[v].through;
        }
        tree[v].ids.push_back(id);
    }
    void insert(std::string_view s) { insert(s, count()); }
    int count_prefix(std::string_view s) const {
        int v = find(s);
        return v < 0 ? 0 : tree[v].through;
    }
    bool search(std::string_view s, bool prefix = false) const {
        int v = find(s);
        return v >= 0 && (prefix ? tree[v].through > 0 : !tree[v].ids.empty());
    }
    bool start_with(std::string_view s) const { return search(s, true); }
    // Trie<2, 0> 用。max_bit は最上位ビットの番号。
    void insert_val(std::uint64_t x, int max_bit = 29) {
        static_assert(K == 2 && Base == 0);
        assert(0 <= max_bit && max_bit < 64);
        char bits[64];
        for (int b = 0; b <= max_bit; ++b) bits[max_bit-b] = (x >> b) & 1;
        insert(std::string_view(bits, max_bit+1));
    }
};
