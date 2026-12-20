# Sparse Table

## 使い方

更新のない配列で、0-indexed の半開区間 `[l,r)` をまとめる。区間和にも使える Disjoint Sparse Table。

```cpp
vi a = {3,1,4,1,5};
sparse_table<ll> st(a,0);
st.c(1,4); // 1+4+1 = 6
st.c(2,2); // 0
```

`op` は結合則を満たす演算にする。空区間では第2引数の単位元を返す。区間最小値なら `op` を `return min(a,b);` に変え、単位元を `LLONG_MAX` にする。

[デフォルト](../../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`rep` を使用。

## コード

```cpp
template<class T>
struct sparse_table{
    ll n;
    T e;
    vector<T> a;
    vector<vector<T>> dp;
    vi lg;

    T op(T a,T b){
        return a+b; // 問題に合わせて単位元も変える
    }

    sparse_table(const vector<T> &a,T e):n(a.size()),e(e),a(a){
        ll w = 1;
        for(;w < n;w *= 2){
            dp.push_back(a);
            auto &d = dp.back();
            for(ll m = w;m < n;m += 2*w){
                // m の左は右から、右は左からまとめる
                for(ll i = m-2;i >= m-w;--i) d[i] = op(a[i],d[i+1]);
                rep(i,m+1,min(n,m+w)) d[i] = op(d[i-1],a[i]);
            }
        }
        lg.resize(w);
        rep(i,2,w) lg[i] = lg[i/2]+1;
    }

    T c(ll l,ll r){
        assert(0 <= l && l <= r && r <= n);
        if(l == r) return e;
        --r;
        if(l == r) return a[l];
        auto &d = dp[lg[l^r]];
        return op(d[l],d[r]);
    }
};
```

## 計算量

演算が定数時間なら構築・空間ともに O(n log n)、取得 O(1)。

[元のメモの参考提出（ABC262）](https://atcoder.jp/contests/abc262/submissions/33687532)
