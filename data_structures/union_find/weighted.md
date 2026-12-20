# Weighted

## 使い方

頂点ごとの値を $P$ として、**$P[y]-P[x]=W$** という制約を追加しながら 2 頂点の値の差を求める。頂点は 0 始まり。

[デフォルトのテンプレート](../../snippets/default.md) の `#include <bits/stdc++.h>`、`using namespace std;`、`ll`、`vi` を使う。マクロは不要。使用例の出力には `o` を使う。

```cpp
Potential_Union_Find uf(4);
uf.unite(0,1,5);  // P[1] - P[0] = 5
uf.unite(2,1,8);  // P[1] - P[2] = 8
if(uf.issame(0,2)) o(uf.diff(0,2)); // -3
o(uf.diff(2,0)); // 3
o(uf.unite(0,2,-3)); // 1（既に成立）
o(uf.unite(0,2,4));  // 0（矛盾するので追加しない）
o(uf.diff(0,2)); // -3
o(uf.s(0)); // 3
o(uf.issame(0,3)); // 0
```

- `unite(x,y,W)` は制約を受け入れられたら `true`。既に同じ成分でも差が一致すれば `true` を返す。矛盾した場合は `false` を返し、それまでの制約を保つ。
- `issame(x,y)` が `true` のときだけ `diff(x,y)` を呼ぶ。別の成分にある頂点間の差はまだ決まっていない。
- `root(x)` は代表元、`s(x)` は成分の頂点数。`w(x)` は $P[x]-P[\mathrm{root}(x)]$ で、併合で代表元が変わると値も変わりうる。
- 経路上の和や符号反転など、途中の計算も含めて `ll` に収まる範囲で使う。

## 計算量

$N$ 頂点で初期化と空間は $O(N)$。ランクによる併合と経路圧縮を行うので、各操作は償却 $O(\alpha(N))$（$\alpha$ は逆アッカーマン関数）。

## コード

```cpp
struct Potential_Union_Find{
    vi par,rank,size,weight;
    Potential_Union_Find(ll n):par(n,-1),rank(n,0),size(n,1),weight(n,0){}

    ll root(ll x){
        if(par[x] == -1) return x;
        ll r = root(par[x]);
        weight[x] += weight[par[x]];
        return par[x] = r;
    }
    bool issame(ll x,ll y){
        return root(x) == root(y);
    }
    bool unite(ll x,ll y,ll W){
        ll rx = root(x),ry = root(y);
        if(rx == ry) return weight[y] - weight[x] == W;

        // P[ry] - P[rx] に直す
        W += weight[x];
        W -= weight[y];
        if(rank[ry] > rank[rx]){
            swap(rx,ry);
            W = -W;
        }
        if(rank[rx] == rank[ry]) ++rank[rx];
        par[ry] = rx;
        size[rx] += size[ry];
        weight[ry] = W;
        return true;
    }
    ll w(ll x){
        root(x);
        return weight[x];
    }
    ll diff(ll x,ll y){
        return w(y) - w(x);
    }
    ll s(ll x){
        return size[root(x)];
    }
};
```
