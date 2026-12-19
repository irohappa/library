# Monoid

```cpp
template <typename Monoid>
struct segment_tree{
    using T = typename Monoid::T;
    
    ll n = 1;
    vector<T> d;
    Monoid m;

    segment_tree(ll n_, Monoid m_ = Monoid()) : m(m_){
        while(n < n_) n *= 2;
        d.assign(n*2, m.e());
    }

    segment_tree(const vector<T>& v, Monoid m_ = Monoid()) : m(m_){
        ll sz = v.size();
        while(n < sz) n *= 2;
        d.assign(n*2, m.e());
        for(ll i = 0; i < sz; ++i) d[i + n] = v[i];
        for(ll i = n - 1; i > 0; --i) d[i] = m.op(d[i*2], d[i*2+1]);
    }

    // i番目をxに更新(up=true) または xを加算/操作(up=false)
    void update(ll i, T x, bool up = true){
        i += n;
        if(up) d[i] = x;
        else d[i] = m.op(d[i], x);
        while(i > 1){
            i /= 2;
            d[i] = m.op(d[i*2], d[i*2+1]);
        }
    }

    // 区間 [l, r) の総積
    T q(ll l, ll r){
        T res_l = m.e();
        T res_r = m.e();
        l += n; r += n;
        while(l < r){
            if(l & 1) res_l = m.op(res_l, d[l++]);
            if(r & 1) res_r = m.op(d[--r], res_r);
            l /= 2; r /= 2;
        }
        return m.op(res_l, res_r);
    }

    // 二分探索系（look_right / look_left）
    // f(acc) が true であるような右端/左端を探す
    template <typename F>
    ll find_first(ll l, F f){
        if (l >= n) return n;
        l += n;
        T acc = m.e();
        do {
            while (l % 2 == 0) l >>= 1;
            if (!f(m.op(acc, d[l]))) {
                while (l < n) {
                    l = 2 * l;
                    if (f(m.op(acc, d[l]))) {
                        acc = m.op(acc, d[l]);
                        l++;
                    }
                }
                return l - n;
            }
            acc = m.op(acc, d[l]);
            l++;
        } while ((l & -l) != l);
        return n;
    }
};

// モノイドの定義例（加算）
struct SumMonoid{
    using T = long long;
    static constexpr T op(const T& a, const T& b){ return a + b; }
    static constexpr T e(){ return 0; }
};

// モノイドの定義例（最大値）
struct MaxMonoid{
    using T = long long;
    static constexpr T op(const T& a, const T& b){ return max(a, b); }
    static constexpr T e(){ return -2e18; } // 十分小さい値
};
```
