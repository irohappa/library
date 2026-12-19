# ACL Segment Tree Template

## 使い方

GNU C++17 で `#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。 ACL の `<atcoder/all>` が必要。添字は 0 始まり、区間は半開区間 `[l,r)`。 ひな形。目的に合わせて `op` と単位元 `e` を書き換える。現在の `op` は左の値を返すだけ。

```cpp
atcoder::segtree<S,op,e> seg(5);
seg.set(0,S(3));
S ans = seg.prod(0,3);
```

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

    return a;
}
S e(){
    return S();
}
```
