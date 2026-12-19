# RAQ RMQ

```cpp
struct RangeAddMin{
    using T = long long; // データの型
    using E = long long; // 操作の型

    static constexpr T op(const T& a, const T& b){ return min(a, b); }
    static constexpr T e(){ return 2e18; } // 単位元

    // データ x に対して操作 f を適用
    static constexpr T mapping(const E& f, const T& x){ 
        return (x == e()) ? x : x + f; 
    }
    // すでに操作 g があるところに、後から操作 f を追加
    static constexpr E composition(const E& f, const E& g){ 
        return f + g; 
    }
    static constexpr E id(){ return 0; } // 操作の単位元
};

// 使い方:
// lazy_segment_tree<RangeAddMin> seg(N);
// seg.apply(l, r, x); // [l, r) に x を足す
// seg.q(l, r);        // [l, r) の最小値を求める
```
