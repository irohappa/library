# Topological Sort

## 使い方

0 始まりの有向グラフで、すべての辺 `v → u` について `v` が `u` より先に来るように頂点を並べる。辺は `g[v]` に `u` を追加する。

[デフォルトのテンプレート](../snippets/default.md)（C++20）の `#include <bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`vvi`、`rep(i,n)`、`sz(a)` を使う。使用例の出力には `o` を使う。

```cpp
vvi g(4);
g[0].push_back(2);
g[1].push_back(2);
g[2].push_back(3);

vi ord = topological_sort(g);
if(sz(ord) == sz(g)) o(ord); // 0 1 2 3
else o(-1);

g[3].push_back(2); // 2 → 3 → 2
ord = topological_sort(g);
if(sz(ord) != sz(g)) o(-1); // -1
```

- 入次数が 0 の頂点から順に取り出す。順序が複数ある場合はそのうち 1 つを返す。辞書順最小とは限らない。
- 閉路があると途中で止まる。`sz(ord) < sz(g)` なら、返った列は取り出せた頂点だけで、グラフ全体のトポロジカル順序は存在しない。
- 多重辺は 1 本ずつ数える。自己ループも閉路として扱う。呼び出しごとに入次数を計算し、`g` は変更しない。

## 計算量

頂点数を $N$、辺数を $M$ として、時間 $O(N+M)$、追加空間 $O(N)$。

## コード

```cpp
vi topological_sort(const vvi &g){
    ll n = sz(g);
    vi deg(n),ord;
    rep(v,n) for(auto u:g[v]) deg[u]++;
    queue<ll> q;
    rep(i,n) if(deg[i] == 0) q.push(i);
    while(!q.empty()){
        ll v = q.front();
        q.pop();
        ord.push_back(v);
        for(auto u:g[v]){
            --deg[u];
            if(deg[u] == 0) q.push(u);
        }
    }
    return ord;
}
```
