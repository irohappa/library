# Range Add and Maximum (ACL)

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。ACL の `#include <atcoder/all>` が必要。`std::map` と区別するため `::map` と書く。元の `e()` は 0 で、実データが常に非負の場合に限る。ここでは負値にも対応するため `LLONG_MIN` を空区間専用に予約し、加算しても変えない。値と加算量は `ll` に収める。

```cpp
atcoder::lazy_segtree<ll,op,e,ll,::map,com,id> seg(vector<ll>{3,1,4});
seg.apply(0,2,5);
ll ans = seg.prod(0,3); // 8
seg.apply(0,3,-10);
ll mx = seg.prod(1,3); // -4
```

## 計算量

構築とメモリは O(N)、更新と取得は 1 回 O(log N)。

## コード

```cpp
ll op(ll a,ll b){
    return max(a,b);
}
ll e(){
    return LLONG_MIN;
}
ll map(ll a,ll b){
    return b == e() ? b : a+b;
}
ll com(ll a,ll b){
    return a + b;
}
ll id(){
    return 0ll;
}
```
