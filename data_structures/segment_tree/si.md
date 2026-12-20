# si

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を前提とする。元の配列長を `N` とし、添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。

区間和。単位元は 0 で、全要素を 0 に初期化する。負の値も扱えるよう、要素の探索用に区間最大値を `mx` に持つ。

`update(i,x,true)` は代入、`false` は加算。`q(l,r)` は空区間なら単位元を返す。計算結果は型 `T` に収める。

- `look_right(l,x)` は `[l,N)` で要素が `x` 以上の最初の添字。なければ `N`。
- `look_left(r,x)` は **右端を含む** `[0,r]` で要素が `x` 以上の最後の添字。なければ `-1`。半開区間 `[0,r)` を探すには `r-1` を渡す。

```cpp
segment_tree<ll> seg(3,0);
seg.update(1,5,true);
seg.update(2,-3,false);
ll ans = seg.q(1,3); // 2
ll i = seg.look_right(0,5); // 1
ll j = seg.look_left(2,5);  // 1
```

## 計算量

構築と空間は O(N)、1 点更新・区間取得は各 O(log N)。 左右の探索も各 O(log N)。

## コード

```cpp
template<typename T>
struct segment_tree{
    ll n = 1,len;
    vector<T> d,mx;
    T valinf;
    segment_tree(ll n_,T inf_):len(n_),valinf(inf_){
        while(len > n) n *= 2;
        d.assign(n*2,valinf);
        mx = d;
    }
    T compare(T x,T y){
        return x+y;
    }
    bool is_lower(T x,T y){
        return x < y;
    }
    void update(ll i,T x,bool up){
        i += n;
        if(up) d[i] = x;
        else d[i] += x;
        mx[i] = d[i];
        while(i > 1){
            i /= 2;
            mx[i] = max(mx[i*2],mx[i*2+1]);
            d[i] = compare(d[i*2],d[i*2+1]);
        }
    }
    T q(ll l,ll r){
        T res = valinf;
        l += n;
        r += n;
        while(l < r){
            if(l & 1) res = compare(res,d[l++]);
            if(r & 1) res = compare(res,d[--r]);
            l /= 2;
            r /= 2;
        }
        return res;
    }
    //[left, len)
    ll look_right(ll left,T x,ll i = 1,ll l = 0,ll r = -1){
        if(r == -1) return min(len,look_right(left,x,1,0,n));
        if(is_lower(mx[i],x) || r<=left) return r;
        if(n <= i) return l;
        ll vl = look_right(left, x, i*2, l, (l+r)/2);
        if(vl == (l+r)/2) return look_right(left, x, i*2+1, (l+r)/2, r);
        return vl;
    }
    //(-inf, right] inside (-inf, right+1)
	//右固定
    ll look_left(ll right,T x,ll i = 1, ll l = 0,ll r = -1){
        if(r == -1) r = n, ++right;
        if(is_lower(mx[i],x) || right <= l) return l-1;
        if(n <= i) return l;
        ll vr = look_left(right, x, i*2+1, (l+r)/2, r);
        if(vr == (l+r)/2-1) return look_left(right, x, i*2, l, (l+r)/2);
        return vr;
    }
};
```
