# RAQ RMQ

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。[本体](README.md) とこのページのコードを一緒に貼る。区間加算・区間最小値。実際の値は常に `e()`（2×10^18）未満とし、加算と作用の合成は `ll` に収める。`seg(N)` だと各葉が加算で変化しない `e()` になる。

```cpp
lazy_segment_tree<RangeAddMin> seg(vector<ll>(5,0));
seg.apply(1,4,3);
seg.apply(2,5,-1);
ll ans = seg.q(0,5); // -1
```

## 計算量

構築とメモリは O(N)、更新と取得は 1 回 O(log N)。

## コード

```cpp
struct RangeAddMin{
    using T = long long; // データの型
    using E = long long; // 操作の型

    static constexpr T op(const T& a, const T& b){ return min(a, b); }
    static constexpr T e(){ return 2'000'000'000'000'000'000LL; } // 単位元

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
```
