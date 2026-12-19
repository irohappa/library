# Range Add and Maximum (ACL)

## 使い方

GNU C++17 で `#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。 ACL の `<atcoder/all>` が必要。添字は 0 始まり、区間は半開区間 `[l,r)`。 元の `e()` は 0。実データが常に非負のときに使う。負値を扱うなら単位元を負の無限大とし、加算しても単位元を保つよう変更する。

```cpp
atcoder::lazy_segtree<ll,op,e,ll,::map,com,id> seg(vector<ll>{3,1,4});
seg.apply(0,2,5);
ll ans = seg.prod(0,3); // 8
```

## コード

```cpp
ll op(ll a,ll b){
    return max(a,b);
}
ll e(){
    return 0ll;
}
ll map(ll a,ll b){
    return a + b;
}
ll com(ll a,ll b){
    return a + b;
}
ll id(){
    return 0ll;
}
```
