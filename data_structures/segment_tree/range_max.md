# Range Maximum (ACL)

## 使い方

GNU C++17 で `#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。 ACL の `<atcoder/all>` が必要。添字は 0 始まり、区間は半開区間 `[l,r)`。 `inf` はすべての値の絶対値以上の正の `ll` 定数。

```cpp
atcoder::segtree<ll,op,e> seg(vector<ll>{3,1,4});
seg.set(1,5);
ll ans = seg.prod(0,3); // 5
```

## コード

```cpp
ll op(ll a,ll b){
    return max(a,b);
}
ll e(){
    return -inf;
}
```
