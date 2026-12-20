# Binary Indexed Tree

- [Inversion Count](inversion_count.md)

## 使い方

長さ `n` の配列をすべて 0 で初期化する。添字は 0 始まりで、`sum(i)` は **i 番目を含む**。

```cpp
binary_indexed_tree<ll> bit(5);
bit.add(1,2);
bit.add(4,3); // {0,2,0,0,3}
bit.sum(1); // 2
ll l = 0,r = 4;
ll s = bit.sum(r-1) - bit.sum(l-1); // [l,r) の和は 2
bit.lower_bound(2); // 1
bit.lower_bound(3); // 4
bit.lower_bound(6); // -1
```

- `add(i,x)` は `0 <= i < n` に `x` を加算する。`sum(-1)` は 0。
- `lower_bound(w)` は各要素が非負のときに使う。`sum(i) >= w` となる最小の添字を返す。空配列や総和不足なら `-1`、空でなく `w <= 0` なら 0。

[デフォルト](../../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll` を使用。`T` は各要素と和が収まる型にする。

## コード

```cpp
template<class T>
struct binary_indexed_tree{
    ll n;
    vector<T> bit;

    binary_indexed_tree(ll N):n(N),bit(n+1,0){}

    // 0-index → 1-index
    void addition(T &x,T y){
        x = x + y;
    }
    void add(ll i,T x){
        assert(0 <= i && i < n);
        for(++i;i <= n;i += i&-i) addition(bit[i],x);
    }
    T sum(ll i){
        assert(-1 <= i && i < n);
        T s = 0;
        // i -= i&-i は i &= i-1 と同じ
        for(++i;i > 0;i -= i&-i) addition(s,bit[i]);
        return s;
    }
    ll lower_bound(T w){
        if(n == 0) return -1;
        if(w <= 0) return 0;
        ll x = 0,r = 1;
        while(r <= n/2) r <<= 1;
        for(;r > 0;r >>= 1){
            if(x+r <= n && bit[x+r] < w){
                w -= bit[x+r];
                x += r;
            }
        }
        return x == n ? -1 : x;
    }
};
```

## 計算量

初期化と空間は O(n)。`add`、`sum`、`lower_bound` は各 O(log n)。
