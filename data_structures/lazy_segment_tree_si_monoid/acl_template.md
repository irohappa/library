# ACL Lazy Segment Tree Template

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。ACL の `#include <atcoder/all>` が必要。`std::map` と区別するため `::map` と書く。問題に合わせて集約・作用・合成・単位元を変更するひな形。ここでは各要素を `a*x+b` に更新し、区間和を 998244353 で割った余りを求める。各葉は長さ 1、空区間は長さ 0。`com(f,g)` は `f(g(x))` を表す。

```cpp
atcoder::lazy_segtree<S,op,e,F,::map,com,id> seg(vector<S>(4,S(0)));
seg.set(0,S(3));
seg.apply(0,4,F{2,1});
seg.apply(0,4,F{3,4});
S ans = seg.prod(0,2); // ans.a.val() は 25+7 = 32
```

## 計算量

構築とメモリは O(N)、更新と取得は 1 回 O(log N)。

## コード

```cpp
using mint = atcoder::modint998244353;
struct S{
    mint a;
    ll len;
    S():a(0),len(0){}
    S(mint x,ll n = 1):a(x),len(n){}
};
S op(S a,S b){
    return S(a.a+b.a,a.len+b.len);
}
S e(){
    return S();
}
struct F{
    mint a = 1,b = 0;
};
S map(F f,S x){
    return S(f.a*x.a+f.b*x.len,x.len);
}
F com(F f,F g){
    return {f.a*g.a,f.a*g.b+f.b};
}
F id(){
    return F();
}
```
