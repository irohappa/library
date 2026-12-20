# Union Find

辺を追加しながら連結判定や連結成分の大きさを求めるときは、このページの通常版を使う。

| 目的 | 実装 |
| --- | --- |
| マスを行・列の組で指定する | [Two Dimensional](two_dimensional.md) |
| 頂点間の値の差を管理する | [Weighted](weighted.md) |
| 過去の時点の連結関係を調べる | [Partially Persistent](partially_persistent.md) |
| 直前の操作を取り消す | [Undo](undo.md) |

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）の `ll`、`vi`、`o` を使う。下のコードを `solve` の前に、例を `solve` の中に貼る。頂点は 0 始まりで、最初はすべて別の集合に属する。

```cpp
Union_Find uf(5);
o(uf.unite(0,1)); // 1
uf.unite(1,2);
o(uf.unite(2,0)); // 0（すでに同じ集合）
o(uf.issame(0,3)); // 0
o(uf.root(0) == uf.root(2)); // 1
o(uf.size(1)); // 3
```

`unite(x,y)` は異なる集合を併合したときだけ `true` を返す。`root(x)` は代表元で、併合すると変わることがある。集合の大きさは `size(x)` で取得する。

## 計算量

n 頂点の初期化と記憶領域は O(n)。ランクによる併合と経路圧縮を使い、`root`、`issame`、`unite`、`size` は 1 回あたり償却 O(α(n))。α は逆アッカーマン関数。

## コード

```cpp
struct Union_Find{
    vi par,rank,Size;
    Union_Find(ll n) : par(n,-1),rank(n,0),Size(n,1){}
    ll root(ll x){
        if(par[x] == -1) return x;
        return par[x] = root(par[x]);
    }
    bool issame(ll x,ll y){
        return root(x) == root(y);
    }
    bool unite(ll x,ll y){
        ll rx = root(x),ry = root(y);
        if(rx == ry) return false;
        if(rank[ry] > rank[rx]) swap(rx,ry);
        if(rank[rx] == rank[ry]) ++rank[rx];
        par[ry] = rx;
        Size[rx] += Size[ry];
        return true;
    }
    ll size(ll x){
        return Size[root(x)];
    }
};
```
