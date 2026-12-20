# Maximum Identity

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を前提とする。元の配列長を `N` とし、添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。

区間最大値を取る最も左の添字を `q(l,r)` で返す。空区間は単位元 `id = N`。第二引数は `X[id]` に置く番兵で、実データと同値でもよい。値は `i != seg.id` を確認して `seg.X[i]` で読む。

`update(i,x,false)` は代入、`true` は加算。加算結果は型 `T` に収める。

```cpp
segment_treeidmax<ll> seg(vector<ll>{3,1,4},numeric_limits<ll>::lowest());
seg.update(1,6,false);
seg.update(2,-2,true);
ll i = seg.q(0,3); // 1
```

## 計算量

構築と空間は O(N)、1 点更新・区間取得は各 O(log N)。

## コード

```cpp
template<typename T>
struct segment_treeidmax{
    //0-index→1-index
    ll n;
    vector<ll> dat;
    vector<T> X;
    T inf;
    ll id;
    segment_treeidmax(vector<T> X_, T inf_) :X(X_), inf(inf_){
        n = 1;
        id = X.size();
        X.push_back(inf_);
        while(n < id) n *= 2;
        dat.resize(n*2,id);
        for(ll i = 0;i < id;++i) dat[i+n] = i;
        for(ll i = n-1;i > 0;--i) dat[i] = compare(dat[i*2], dat[i*2+1]);
    }
    // compareと初期値をいじる
    ll compare(ll x,ll y){
        if(x == id) return y;
        if(y == id) return x;
        ll a = (X[x]>=X[y]?x:y);
        return a;
    }
    //X[index] = val;
    // isadd == true : add
    // else update
    void update(ll index,T val,bool isadd){
        if(isadd) X[index] += val;
        else X[index] = val;
        index += n;
        while(index > 1){
            index /= 2;
            dat[index] = compare(dat[index*2],dat[index*2+1]);
        }
        return;
    }
    //[a,b),[l,r)
    //q(a,b,1,n+1,1) から再帰する
    ll q(ll a,ll b,ll l,ll r,ll x){
        //範囲外
        if(r<=a || b<=l) return id;
        //完全に含む
        if(a<=l && r<=b) return dat[x];
        ll nr = q(a,b,l,(l+r)/2,x*2);
        ll nl = q(a,b,(r+l)/2,r,x*2+1);
        return compare(nr,nl);
    }
    ll q(ll l,ll r){
        ++l;
        ++r;
        return q(l,r,1,n+1,1);
    }
};
```
