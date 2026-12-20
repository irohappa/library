# Edge Values

[https://atcoder.jp/contests/abc294/submissions/40194268](https://atcoder.jp/contests/abc294/submissions/40194268)

## 使い方

GNU C++20 の [デフォルト](../../snippets/default.md) に [Euler Tour](../euler_tour.md)、[LCA](lca.md)、下のコードの順に貼る。型・マクロ・ACL は LCA と共通。g は 0-indexed の空でない無向木。根は省略すると 0。

```cpp
vvi g = {{1,2},{0,3},{0},{1}};
vi a = {0,3,5,7}; // a[v] は親と v の間の重み
edge_sum s(g,a,0);
assert(s.root_sum(3) == 10);
assert(s.prod(3,2) == 15);
s.set(3,1,-2); // 辺の両端はどちらが先でもよい
assert(s.prod(3,2) == 6);
assert(s.prod(1,1) == 0);
```

a は長さ n で根の値は無視する。更新には木に存在する辺を指定する。重みの符号反転や途中の和・差も ll に収まること。

子 v の `in[v]` に重み、`out[v]` にその負を置く。`[0,in[v]+1)` の和では、すでに出た部分木の寄与が消え、根から v までの辺だけが残る。u と v への和を足すと LCA までの辺が二重になるので、その分を引く。部分木の内部の辺を足す場合は [退出位置を 0 にする](README.md)。

## 計算量

構築時間・空間 O(n)、辺の代入とパス和は各 O(log n)。

## コード

```cpp
struct edge_sum : tour_lca{
    static ll op(ll x,ll y){ return x+y; }
    static ll e(){ return 0; }
    atcoder::segtree<ll,op,e> seg;

    edge_sum(const vvi &g,const vi &a,ll root = 0):tour_lca(g,root){
        ll n = sz(g);
        vi b(n*2);
        rep(v,n){
            if(v == root) continue;
            b[in[v]] = a[v];
            b[out[v]] = -a[v];
        }
        seg = atcoder::segtree<ll,op,e>(b);
    }

    void set(ll u,ll v,ll x){
        if(par[u] == v) swap(u,v);
        assert(par[v] == u);
        seg.set(in[v],x);
        seg.set(out[v],-x);
    }

    ll root_sum(ll v) const{
        return seg.prod(0,in[v]+1);
    }

    ll prod(ll u,ll v) const{
        return root_sum(u)+root_sum(v)-2*root_sum(lca(u,v));
    }
};
```
