# Traversal

## 使い方

GNU C++20 の [デフォルト](../snippets/default.md) に貼る。`<bits/stdc++.h>`、`using namespace std;`、`ll = long long`、`vi = vector<ll>`、`vvi = vector<vi>`、`vp = vector<pair<ll,ll>>`、`sz`（ssize）、`rall` を使う。g は 0-indexed の空でない無向木の隣接リスト。

```cpp
vvi g = {{1,2},{0,3},{0},{1}};
vi sub(sz(g),1),done(sz(g));
for(auto [d,v]:traversal(g,0)){ // 3,2,1,0 の順
    for(auto u:g[v]){
        if(!done[u]) continue;
        sub[v] += sub[u];
    }
    done[v] = 1;
}
assert(sub == vi({4,2,1,1}));
```

根（省略時は 0）からの辺数と頂点番号のペアを降順に返す。同じ深さでは番号が大きい順。子が親より先に来るので木 DP に使える。

## 計算量

探索 O(n)、ソート O(n log n)、空間 O(n)。

## コード

```cpp
vp traversal(const vvi &g,ll root = 0){
    vi par(sz(g),-1);
    vp dist = {{0,root}};
    for(ll i = 0;i < sz(dist);++i){
        auto [d,v] = dist[i];
        for(auto u:g[v]){
            if(u == par[v]) continue;
            par[u] = v;
            dist.emplace_back(d+1,u);
        }
    }
    sort(rall(dist));
    return dist;
}
```
