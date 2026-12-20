# Segment Tree On Tree

- [Edge Values](edge_values.md)
- [LCA](lca.md)

## 使い方

GNU C++20 の [デフォルト](../../snippets/default.md) に [Euler Tour](../euler_tour.md) と下のコードを順に貼る。Euler Tour の前提に加えて ACL の `<atcoder/segtree>`（`<atcoder/all>` に含まれる）と `rep` を使う。g は 0-indexed の空でない無向木。根は省略すると 0。

```cpp
vvi g = {{1,2},{0,3},{0},{1}};
vi a = {2,3,5,7};
subtree_sum s(g,a,0);
assert(s.prod(1) == 10); // 頂点 1,3
s.set(3,-1);
assert(s.prod(1) == 2);

a[0] = 0; // 根には親辺がない
subtree_sum edge(g,a);
assert(edge.prod(1,true) == 7); // 辺 1-3 のみ
assert(edge.prod(3,true) == 0);
```

長さ n の a を用意し、入る位置にだけ値を置く。出る位置はすべて 0。和が ll に収まること。

| 求める和 | a[v] | 半開区間 |
| --- | --- | --- |
| v を含む部分木の頂点 | 頂点 v の値 | `[in[v],out[v])` |
| 部分木の内部の辺 | 親と v を結ぶ辺の値 | `[in[v]+1,out[v])` |

辺の更新は子を指定して `set(子,値)`。根からのパス和を取る場合は [退出時に値を引く](edge_values.md)。元の深さ配列 memo を使う方法は [LCA](lca.md) にまとめた。

## 計算量

構築時間・空間 O(n)、一点代入と部分木の和は各 O(log n)。

## コード

```cpp
struct subtree_sum : euler_tour{
    static ll op(ll x,ll y){ return x+y; }
    static ll e(){ return 0; }
    atcoder::segtree<ll,op,e> seg;

    subtree_sum(const vvi &g,const vi &a,ll root = 0):euler_tour(g,root){
        ll n = sz(g);
        vi b(n*2);
        rep(v,n) b[in[v]] = a[v];
        seg = atcoder::segtree<ll,op,e>(b);
    }

    void set(ll v,ll x){
        seg.set(in[v],x);
    }

    ll prod(ll v,bool is_edge = false) const{
        return seg.prod(in[v]+is_edge,out[v]);
    }
};
```
