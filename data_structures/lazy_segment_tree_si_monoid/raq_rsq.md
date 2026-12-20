# RAQ RSQ

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。[本体](README.md) とこのページのコードを一緒に貼る。区間加算・区間和。各葉は `{値,1}`。単位元 `{0,0}` は長さ 0 なので加算しても変わらない。積・和・遅延加算量はすべて `ll` に収める。

```cpp
vector<RangeAddSum::Node> init(5,{0,1});
lazy_segment_tree<RangeAddSum> seg(init);
seg.apply(1,4,3);
seg.apply(2,5,-1);
ll ans = seg.q(1,4).val; // 3+2+2 = 7
```

## 計算量

構築とメモリは O(N)、更新と取得は 1 回 O(log N)。

## コード

```cpp
struct RangeAddSum{
    struct Node{
        long long val;
        long long len;
    };
    using T = Node;
    using E = long long;

    static constexpr T op(const T& a, const T& b){
        return {a.val + b.val, a.len + b.len};
    }
    static constexpr T e(){ return {0, 0}; }

    // fを加算すると、合計は (f * 区間の長さ) だけ増える
    static constexpr T mapping(const E& f, const T& x){
        return {x.val + f * x.len, x.len};
    }
    static constexpr E composition(const E& f, const E& g){
        return f + g;
    }
    static constexpr E id(){ return 0; }
};
```
