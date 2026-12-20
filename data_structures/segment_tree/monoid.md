# Monoid

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を前提とする。元の配列長を `N` とし、添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。

`Monoid` に型 `T`、結合的な `op`、左右の単位元 `e()` を用意する。長さ指定なら全要素を単位元で初期化する。和は 0、最大値は `ll` の最小値が単位元。和は `ll` に収める。

`q(l,r)` は左から順に畳み込み、空区間は `e()`。非可換でもよい。`update(i,x)` は代入、第三引数を `false` にすると `op(現在値,x)` で更新する。

`find_first(l,f)` は `f(q(l,r))` が真となる最大の `r` を返す。次の要素を含めると初めて偽になる位置で、最後まで真なら `N`。`f(e())` は真で、右へ伸ばして一度偽になったら真に戻らないこと。例の和の探索では全要素が非負。

```cpp
segment_tree<SumMonoid> seg(vector<ll>{2,1,4});
seg.update(0,3);
seg.update(1,2,false);
ll ans = seg.q(0,2); // 6
ll r = seg.find_first(0,[](ll x){ return x <= 6; }); // 2
segment_tree<MaxMonoid> mx(3);
mx.update(1,-5);
ll v = mx.q(0,3); // -5
```

## 計算量

構築と空間は O(N)、1 点更新・区間取得は各 O(log N)。 探索も O(log N)。各演算・判定・コピーを O(1) とする。

## コード

```cpp
template <typename Monoid>
struct segment_tree{
    using T = typename Monoid::T;
    
    ll n = 1,len;
    vector<T> d;
    Monoid m;

    segment_tree(ll n_, Monoid m_ = Monoid()) : len(n_),m(m_){
        while(n < n_) n *= 2;
        d.assign(n*2, m.e());
    }

    segment_tree(const vector<T>& v, Monoid m_ = Monoid()) : len(v.size()),m(m_){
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

    // 右方向の二分探索
    // f(q(l,r)) が true である最大の r を探す
    template <typename F>
    ll find_first(ll l, F f){
        if(l >= len) return len;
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
        return len;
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
    static constexpr T e(){ return numeric_limits<T>::lowest(); } // 十分小さい値
};
```
