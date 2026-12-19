#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <utility>
#include <vector>

// Disjoint Sparse Table。結合則を満たす演算で静的な区間を集約する。
// 構築・空間 O(n log n)、[l,r) の取得 O(1)。空区間には単位元を返す。
template<class T, class Op = std::plus<T>>
class sparse_table {
    std::vector<T> a;
    T identity;
    Op op;
    std::vector<std::vector<T>> levels;
    std::vector<int> lg;
public:
    sparse_table(std::vector<T> values, T unit, Op combine = Op{})
        : a(std::move(values)), identity(unit), op(combine) {
        const std::size_t n = a.size();
        std::size_t width = 1;
        for (; width < n; width *= 2) {
            levels.push_back(a);
            auto& row = levels.back();
            for (std::size_t mid = width; mid < n; mid += 2*width) {
                // 境界の左は suffix、右は prefix。演算順を保つ。
                for (auto i = mid-1; i > mid-width; --i)
                    row[i-1] = op(a[i-1], row[i]);
                for (auto i = mid+1; i < std::min(n, mid+width); ++i)
                    row[i] = op(row[i-1], a[i]);
            }
        }
        lg.resize(width);
        for (std::size_t i = 2; i < width; ++i) lg[i] = lg[i/2]+1;
    }
    T c(std::size_t l, std::size_t r) const {
        assert(l <= r && r <= a.size());
        if (l == r) return identity;
        if (l+1 == r) return a[l];
        const auto& row = levels[lg[l ^ (r-1)]];
        return op(row[l], row[r-1]);
    }
};
