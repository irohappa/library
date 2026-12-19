# ACL Lazy Segment Tree Template

## 使い方

GNU C++17 で `#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。 ACL の `<atcoder/all>` が必要。添字は 0 始まり、区間は半開区間 `[l,r)`。 `using mint = atcoder::modint998244353;` を定義する。ひな形なので、集約・作用・合成・単位元と `F` の初期値を問題に合わせて実装する。

```cpp
atcoder::lazy_segtree<S,op,e,F,::map,com,id> seg(5);
seg.set(0,S(3));
seg.apply(0,2,F{});
S ans = seg.prod(0,3);
```

## コード

```cpp
struct S{
    mint a;
    S(){
        a = 0;
    }
    S(mint x):a(x){}
};
S op(S a,S b){

    return a;
}
S e(){
    return S();
}
struct F{
    ll a,b;
    F(){}
};
S map(F a,S b){

    return b;
}
F com(F f,F g){

    return f;
}
F id(){
    return F();
}
```
