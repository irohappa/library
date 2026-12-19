# Lazy Segment Tree si Monoid

- [ACL Lazy Segment Tree Template](acl_template.md)
- [Range Add and Maximum (ACL)](range_add_max.md)
- [RAQ RMQ](raq_rmq.md)
- [RAQ RSQ](raq_rsq.md)
- [Example](example.md)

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
        if(lz[k] != m.id()){
            all_apply(2*k, lz[k]);
            all_apply(2*k + 1, lz[k]);
            lz[k] = m.id();
        }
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
