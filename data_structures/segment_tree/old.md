# Old

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を前提とする。元の配列長を `N` とし、添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。

旧版の区間最小値。`q(l,r)` は空区間なら第二引数の単位元を返す。単位元は更新後も含めたすべての値以上にする。

`update(i,x,false)` は代入、`true` は加算。加算結果は型 `T` に収める。

```cpp
segment_tree<ll> seg(vector<ll>{3,1,4},numeric_limits<ll>::max());
seg.update(1,6,false);
seg.update(2,-2,true);
ll ans = seg.q(0,3); // 2
```

## 計算量

構築と空間は O(N)、1 点更新・区間取得は各 O(log N)。

## コード

```cpp
template<typename T>
struct segment_tree{
    //0-index→1-index
    ll n;
    vector<T> dat;
    T inf_;
    segment_tree(vector<T> X, T INF_) : inf_(INF_){
        n = 1;
        while(n < (ll)X.size()) n *= 2;
        dat.resize(n*2,inf_);
        for(ll i = 0;i < (ll)X.size();++i) dat[i+n] = X[i];
        for(ll i = n-1;i > 0;--i) dat[i] = compare(dat[i*2], dat[i*2+1]);
    }
    // compareと初期値をいじる
    T compare(T x, T y){
        return min(x,y);
    }
    //dat[index] = val;
    // isadd == true : add
    // else update
    void update(ll index,T val,bool isadd){
        index += n;
        if(isadd) dat[index] += val;
        else dat[index] = val;
        while(index > 1){
            index /= 2;
            dat[index] = compare(dat[index*2],dat[index*2+1]);
        }
        return;
    }
    //[a,b),[l,r)
    //q(a,b,1,n+1,1) から再帰する
    T q(ll a,ll b,ll l,ll r,ll x){
        //範囲外
        if(r<=a || b<=l) return inf_;
        //完全に含む
        if(a<=l && r<=b) return dat[x];
        T nr = q(a,b,l,(l+r)/2,x*2);
        T nl = q(a,b,(r+l)/2,r,x*2+1);
        return compare(nr,nl);
    }
    T q(ll l,ll r){
        ++l;
        ++r;
        return q(l,r,1,n+1,1);
    }
};
```
