# Example

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。[本体](README.md) とこのページのコードを一緒に貼る。各要素の `l,r` を個別に上書きする例。元の名前は `RangeAddSum` だが、`val` は固定で、加算には [RAQ RSQ](raq_rsq.md) を使う。同名のため併用時は改名する。

`Node` は `{val,l,r}`。非空区間では `val` の総和（`ll` の範囲内）と先頭要素の `l,r` を返す。`l,r` は非負で同じ値でもよい。作用の `-1` はその欄を変更しない。後の指定が優先される。

```cpp
vector<RangeAddSum::Node> a = {{3,0,1},{4,1,2}};
lazy_segment_tree<RangeAddSum> seg(a);
seg.apply(0,2,{5,5});
seg.apply(0,2,{7,-1});
auto x = seg.q(1,2); // {4,7,5}
ll ans = seg.q(0,2).val; // 7
```

## 計算量

構築とメモリは O(N)、更新と取得は 1 回 O(log N)。

## コード

```cpp
struct RangeAddSum{
    struct Node{
        long long val;
        long long l;
        long long r;
        bool operator==(const Node& other) const {
            return l == other.l && r == other.r && val == other.val;
        }
        bool operator!=(const Node& other) const {
            return !(*this == other);
        }
    };
    using T = Node;
    struct E{
        ll l;
        ll r;
        bool operator==(const E& other) const {
            return l == other.l && r == other.r;
        }
        bool operator!=(const E& other) const {
            return !(*this == other);
        }
    };

    static constexpr T op(const T& a, const T& b){
        if(a.l == -1) return b;
        if(b.l == -1) return a;
        T c = a;
        c.val += b.val;
        return c;
    }
    static constexpr T e(){ return {0, -1,-1}; }

    // fを作用するで
    static constexpr T mapping(const E& f, const T& x){
        if(x.l == -1) return x;
        T a = x;
        if(f.l != id().l) a.l = f.l;
        if(f.r != id().r) a.r = f.r;
        return a;
    }
    // g あるところに f を作用する
    static constexpr E composition(const E& f, const E& g){
        E h = g;
        if(f.l != -1) h.l = f.l;
        if(f.r != -1) h.r = f.r;
        return h;
    }
    static constexpr E id(){ return {-1,-1}; }
};
```
