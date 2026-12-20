# Lazy Segment Tree si Monoid

- [ACL Lazy Segment Tree Template](acl_template.md)
- [Range Add and Maximum (ACL)](range_add_max.md)
- [RAQ RMQ](raq_rmq.md)
- [RAQ RSQ](raq_rsq.md)
- [Example](example.md)

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。下の本体と、使うモノイド（例は [RangeAddSum](raq_rsq.md)）を貼る。[代入版](../lazy_segment_tree_val.md) と同名なので併用時は改名する。

```cpp
vector<RangeAddSum::Node> a = {{3,1},{1,1},{4,1}};
lazy_segment_tree<RangeAddSum> seg(a);
seg.apply(0,2,5);
seg.set(1,{2,1});
ll ans = seg.q(0,3).val; // 8+2+4 = 14
```

- `seg(N)` は全要素が `e()`。初期値が 0 の配列には各ページのベクタ例を使う。
- `apply(l,r,f)` は区間に作用し、`set(p,x)` は 1 点を上書きする（`0 <= p < N`）。`q(l,r)` は左から順に集約する。空区間の更新は何もせず、取得は `e()`。
- `T` の結合的な演算 `op` の単位元は `e()`。作用 `E` の単位元は `id()`。各作用は `op` に分配できるようにする。
- `composition(f,g)` は **先に g、後に f**。つまり `mapping(composition(f,g),x) == mapping(f,mapping(g,x))`。子に残った古い操作に親から来た新しい操作を重ねる。

## 計算量

構築とメモリは O(N)、更新と取得は 1 回 O(log N)。 各演算は O(1) とする。

## コード

```cpp
template <typename Monoid>
struct lazy_segment_tree{
    using T = typename Monoid::T;
    using E = typename Monoid::E;

    ll n = 1;
    ll log = 0;
    vector<T> d;
    vector<E> lz;
    Monoid m;

    lazy_segment_tree(ll n_, Monoid m_ = Monoid()) : m(m_){
        while(n < n_){ n *= 2; log++; }
        d.assign(n*2, m.e());
        lz.assign(n, m.id());
    }

    lazy_segment_tree(const vector<T>& v, Monoid m_ = Monoid()) : m(m_){
        ll sz = v.size();
        while(n < sz){ n *= 2; log++; }
        d.assign(n*2, m.e());
        lz.assign(n, m.id());
        for(ll i = 0; i < sz; ++i) d[i + n] = v[i];
        for(ll i = n - 1; i > 0; --i) update_node(i);
    }

    void update_node(ll k){
        d[k] = m.op(d[2*k], d[2*k + 1]);
    }

    void all_apply(ll k, E f){
        d[k] = m.mapping(f, d[k]);
        if(k < n) lz[k] = m.composition(f, lz[k]);
    }

    void push(ll k){
        all_apply(2*k,lz[k]);
        all_apply(2*k+1,lz[k]);
        lz[k] = m.id();
    }

    // --- 公開関数 ---

    // 区間 [l, r) に操作 f を適用
    void apply(ll l, ll r, E f){
        if(l == r) return;
        l += n; r += n;

        for(ll i = log; i >= 1; i--){
            if(((l >> i) << i) != l) push(l >> i);
            if(((r >> i) << i) != r) push((r - 1) >> i);
        }

        ll l2 = l, r2 = r;
        while(l < r){
            if(l & 1) all_apply(l++, f);
            if(r & 1) all_apply(--r, f);
            l >>= 1; r >>= 1;
        }
        l = l2; r = r2;

        for(ll i = 1; i <= log; i++){
            if(((l >> i) << i) != l) update_node(l >> i);
            if(((r >> i) << i) != r) update_node((r - 1) >> i);
        }
    }

    // 1点更新 (旧セグ木の update と同じ挙動が必要な場合)
    void set(ll p, T x){
        p += n;
        for(ll i = log; i >= 1; i--) push(p >> i);
        d[p] = x;
        for(ll i = 1; i <= log; i++) update_node(p >> i);
    }

    // 区間 [l, r) の演算結果
    T q(ll l, ll r){
        if(l == r) return m.e();
        l += n; r += n;

        for(ll i = log; i >= 1; i--){
            if(((l >> i) << i) != l) push(l >> i);
            if(((r >> i) << i) != r) push((r - 1) >> i);
        }

        T sml = m.e(), smr = m.e();
        while(l < r){
            if(l & 1) sml = m.op(sml, d[l++]);
            if(r & 1) smr = m.op(d[--r], smr);
            l >>= 1; r >>= 1;
        }
        return m.op(sml, smr);
    }
};
```
