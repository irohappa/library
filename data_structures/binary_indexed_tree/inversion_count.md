# Inversion Count

## 使い方

`i < j` かつ `a[i] > a[j]` となる組の数を求める。`n` には配列の長さを渡す。

```cpp
vi a = {10,-3,10,2};
binary_indexed_tree_counter<ll> c(a.size(),a);
ll ans = c.cnt; // 3
// c.b = {0,1,0,2}
// c.vals = {-3,2,10}
```

`b[i]` は左にある `a[i]` より大きい要素の個数で、総和が `cnt`。座標圧縮で同じ値には同じ順位を割り当てる。順位を `k` とすると、`sum(k)` は左にある **同じ値も含めた** `a[i]` 以下の個数なので、`i - sum(k)` で重複を転倒から除ける。

構築後の [BIT](README.md) は各値の出現回数を持つ。`add` と `sum` の添字は `vals` の 0 始まりの順位。`lower_bound(w)` は正の `w` に対して小さい方から `w` 番目の値の順位を返し、該当なしなら `-1`。構築後に `add` しても `b` と `cnt` は変わらない。

[デフォルト](../../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`rep`、`all`、`uniq` を使用。`T` は入力値の型で、大小と等値を比較できること。個数と転倒数は `ll` に収まること。

## コード

```cpp
template<class T>
struct binary_indexed_tree_counter{
    ll n,cnt;
    vector<T> a,vals;
    vi bit,b;

    binary_indexed_tree_counter(ll N,const vector<T> &a):n(N),cnt(0),a(a),vals(a){
        assert(n == (ll)a.size());
        uniq(vals);
        bit.resize(vals.size()+1);
        b.resize(n);
        rep(i,n){
            ll k = std::lower_bound(all(vals),a[i]) - vals.begin();
            b[i] = i - sum(k);
            add(k,1);
            cnt += b[i];
        }
    }

    // 0-index → 1-index
    void addition(ll &x,ll y){
        x = x + y;
    }
    void add(ll i,ll x){
        ll m = vals.size();
        assert(0 <= i && i < m);
        for(++i;i <= m;i += i&-i) addition(bit[i],x);
    }
    ll sum(ll i){
        ll m = vals.size();
        assert(-1 <= i && i < m);
        ll s = 0;
        // i -= i&-i は i &= i-1 と同じ
        for(++i;i > 0;i -= i&-i) addition(s,bit[i]);
        return s;
    }
    ll lower_bound(ll w){
        ll m = vals.size();
        if(m == 0) return -1;
        if(w <= 0) return 0;
        ll x = 0,r = 1;
        while(r <= m/2) r <<= 1;
        for(;r > 0;r >>= 1){
            if(x+r <= m && bit[x+r] < w){
                w -= bit[x+r];
                x += r;
            }
        }
        return x == m ? -1 : x;
    }
};
```

## 計算量

構築は座標圧縮を含めて O(n log n)、空間は O(n)。構築後の `cnt` と `b[i]` の参照は O(1)。
