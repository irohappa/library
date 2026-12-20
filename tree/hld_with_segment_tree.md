# HLD With Segment Tree

## 使い方

GNU C++20 の [デフォルト](../snippets/default.md) に [HL 分解](heavy_light_decomposition.md) と下のコードを順に貼る。HL 分解の前提に加えて `V<T> = vector<T>` と ACL の `segtree` を使う。デフォルトの `#include <atcoder/all>` に含まれる。

頂点は 0-indexed。`a[v]` に頂点 v の初期値を入れる。

```cpp
vvi g = {{1},{0,2,3},{1},{1,4},{3}};
vi a = {1,2,3,4,5};
hld_segtree seg(g,2,a);
assert(seg.path_prod(0,4) == 12); // 0 → 1 → 3 → 4
assert(seg.subtree_prod(3) == 9); // 3,4
seg.set(3,10);
assert(seg.path_prod(0,4) == 18);
assert(seg.subtree_prod(3) == 15);

// 辺は子の頂点に置く。根 2 の位置は単位元にする
a[2] = unit();
hld_segtree edge(g,2,a);
assert(edge.path_prod(0,4,true) == 10); // LCA の 1 を除く
assert(edge.subtree_prod(3,true) == 5); // 辺 3-4 のみ
```

和以外を求めるときは、値の型 `T`、結合演算 `merge_val(x,y)`、単位元 `unit()` を書き換える。各区間の順方向と逆方向の積を持つので、非可換な演算でも `path_prod(u,v)` は u から v の順になる。`subtree_prod(v)` は HL 分解の `id` 順。空区間の積は単位元。

## 計算量

値のコピー・演算が O(1) のとき、構築時間・空間は O(n)。一点代入と部分木の積は O(log n)、パスの積は O(log² n)。

## コード

```cpp
using T = ll;
T merge_val(T x,T y){ return x+y; }
T unit(){ return 0; }

struct S{
    T fwd,rev;
};
S op(S a,S b){
    return {merge_val(a.fwd,b.fwd),merge_val(b.rev,a.rev)};
}
S e(){
    return {unit(),unit()};
}

struct hld_segtree{
    heavy_light_decomposition h;
    atcoder::segtree<S,op,e> seg;

    hld_segtree(const vvi &g,ll root,const V<T> &a):h(sz(g),root,g){
        ll n = sz(g);
        assert(sz(a) == n);
        V<S> b(n);
        rep(v,n) b[h.id[v]] = {a[v],a[v]};
        seg = atcoder::segtree<S,op,e>(b);
    }

    void set(ll v,T x){
        seg.set(h.id[v],{x,x});
    }

    T path_prod(ll u,ll v,bool is_edge = false) const{
        T ans = unit();
        h.path_query(u,v,is_edge,[&](ll l,ll r,bool rev){
            auto x = seg.prod(l,r);
            ans = merge_val(ans,rev ? x.rev : x.fwd);
        });
        return ans;
    }

    T subtree_prod(ll v,bool is_edge = false) const{
        auto [l,r] = h.subtree_range(v,is_edge);
        return seg.prod(l,r).fwd;
    }
};
```

## メモ

つよつよ

[Library Checker](https://judge.yosupo.jp/submission/368374)
