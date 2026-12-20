# Lazy Segment Tree Val

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。区間代入・区間最小値。`add(l,r,x)` は各要素を **x に上書き** する。区間加算には [RangeAddMin](lazy_segment_tree_si_monoid/raq_rmq.md) を使う。本体の型名が同じなので併用時は改名する。

```cpp
lazy_segment_tree<ll> seg(vector<ll>{3,1,4},LLONG_MAX,0);
seg.add(0,2,5);
ll ans = seg.q(0,3); // 4
seg.add(1,3,0);
ll mn = seg.q(0,2); // 0
```

`T` は大小比較できる数値型。第 2 引数は最小値の単位元（すべての値以上）で、空区間にもこれを返す。第 3 引数は遅延配列の初期値。保留中かどうかを別に持つので初期値と同じ値も代入できる。空区間への代入は何もしない。

## 計算量

構築とメモリは O(N)、更新と取得は 1 回 O(log N)。

## コード

```cpp
template<typename T>
struct lazy_segment_tree{
    ll n = 1;
    vector<T> dat,lazy;
    vector<bool> pending;
    T valinf,lazyinf;
    lazy_segment_tree(const vector<T>& x,T valINF,T lazyINF):valinf(valINF),lazyinf(lazyINF){
        while(n < (ll)x.size()) n *= 2;
        dat.assign(n*2,valinf);
        lazy.assign(n*2,lazyinf);
        pending.assign(n*2,false);
        for(ll i = 0;i < (ll)x.size();++i) dat[i+n] = x[i];
        for(ll i = n-1;i >= 1;--i) dat[i] = min(dat[i*2],dat[i*2+1]);
    }
    void assign_node(ll i,T x){
        dat[i] = x;
        if(i < n){
            lazy[i] = x;
            pending[i] = true;
        }
    }
    void eval(ll i){
        if(!pending[i]) return;
        assign_node(i*2,lazy[i]);
        assign_node(i*2+1,lazy[i]);
        pending[i] = false;
    }
    void add(ll l,ll r,T val){
        if(l < r) add(l,r,val,0,n,1);
    }
    void add(ll a,ll b,T val,ll l,ll r,ll i){
        if(b <= l || r <= a) return;
        if(a <= l && r <= b){
            assign_node(i,val);
            return;
        }
        eval(i);
        add(a,b,val,l,(l+r)/2,i*2);
        add(a,b,val,(l+r)/2,r,i*2+1);
        dat[i] = min(dat[i*2],dat[i*2+1]);
    }
    T q(ll a,ll b,ll l,ll r,ll i){
        if(r <= a || b <= l) return valinf;
        if(a <= l && r <= b) return dat[i];
        eval(i);
        return min(q(a,b,l,(l+r)/2,i*2),q(a,b,(l+r)/2,r,i*2+1));
    }
    T q(ll l,ll r){
        return l == r ? valinf : q(l,r,0,n,1);
    }
};
```
