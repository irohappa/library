# ACL Segment Tree Template

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を前提とする。ACL の `#include <atcoder/segtree>` も必要。元の配列長を `N` とし、添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。

区間和のひな形。長さ指定では全要素が `e()`（和では 0）。元の左辺だけを返す `op` は左単位元を持たないため、加算に変更した。用途に合わせて結合的な `op` と左右の単位元 `e()` をセットで変える。和は `ll` に収める。 空区間の `prod(l,l)` は `e()`。

```cpp
atcoder::segtree<S,op,e> seg(5);
seg.set(0,S(3));
seg.set(2,S(4));
ll ans = seg.prod(0,3).a; // 7
```

## 計算量

構築と空間は O(N)、1 点更新・区間取得は各 O(log N)。

## コード

```cpp
struct S{
    ll a;
    S(){
        a = 0;
    }
    S(ll x):a(x){}
};
S op(S a,S b){
    return S(a.a+b.a);
}
S e(){
    return S();
}
```
