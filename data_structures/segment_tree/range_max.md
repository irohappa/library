# Range Maximum (ACL)

## 使い方

GNU C++17、`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を前提とする。ACL の `#include <atcoder/segtree>` も必要。元の配列長を `N` とし、添字は 0 始まり、区間は半開区間 `[l,r)`（`0 <= l <= r <= N`）。

区間最大値。単位元は `ll` の最小値。元の `-inf` より小さい値も扱える。 空区間の `prod(l,l)` は `e()`。

```cpp
atcoder::segtree<ll,op,e> seg(vector<ll>{3,1,4});
seg.set(1,5);
ll ans = seg.prod(0,3); // 5
```

## 計算量

構築と空間は O(N)、1 点更新・区間取得は各 O(log N)。

## コード

```cpp
ll op(ll a,ll b){
    return max(a,b);
}
ll e(){
    return numeric_limits<ll>::lowest();
}
```
