# LCA

[https://codeforces.com/contest/1062/submission/199905421](https://codeforces.com/contest/1062/submission/199905421)

## 使い方

GNU C++20 の [デフォルト](../../snippets/default.md) に [Euler Tour](../euler_tour.md) と下のコードを順に貼る。Euler Tour の前提に加えて ACL の `<atcoder/segtree>`（`<atcoder/all>` に含まれる）と `rep` を使う。g は 0-indexed の空でない無向木。根は省略すると 0。 `pa = pair<ll,ll>`、`vp = vector<pa>`、`inf`（n より大きい値）も必要。

```cpp
vvi g = {{1,2},{0,3},{0},{1}};
tour_lca t(g,0);
assert(t.lca(3,2) == 0);
assert(t.lca(1,3) == 1);
assert(t.lca(2,2) == 2);
```

memo に現在の (深さ,頂点) を記録する。v に入ったら v、出たら親に戻るので深さは `dist[v]-1`。根を出る最後の位置は単位元にする。

`in[u] <= in[v]` にそろえると、u に入ってから v に入るまでに通る最も浅い頂点が最近共通祖先。両端を含めるので右端は `in[v]+1`。重み付きの木でも深さには辺数を使う。

## 計算量

構築時間・空間 O(n)、LCA は O(log n)。

## コード

```cpp
struct tour_lca : euler_tour{
    static pa op(pa x,pa y){ return min(x,y); }
    static pa e(){ return {inf,-1}; }
    atcoder::segtree<pa,op,e> segd;

    tour_lca(const vvi &g,ll root = 0):euler_tour(g,root){
        ll n = sz(g);
        vp memo(n*2,e());
        rep(v,n){
            memo[in[v]] = {dist[v],v};
            if(v != root) memo[out[v]] = {dist[v]-1,par[v]};
        }
        segd = atcoder::segtree<pa,op,e>(memo);
    }

    ll lca(ll u,ll v) const{
        if(in[u] > in[v]) swap(u,v);
        return segd.prod(in[u],in[v]+1).second;
    }
};
```
