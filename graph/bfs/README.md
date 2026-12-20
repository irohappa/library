# BFS

- [Grid](grid.md)

各辺のコストが 1 の有向・無向グラフで、始点から各頂点までの最小辺数を求める。コスト 0 の辺もある場合は [0-1 BFS](../zero_one_bfs.md) を使う。

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）の `solve()` の前にコードを、`solve()` の中に例を貼る。`#include <bits/stdc++.h>`、`using namespace std;`、型 `ll,vi,vvi`、定数 `inf`、例では出力関数 `o` を使う。

頂点番号は 0 始まり。`bfs(g,s)` は隣接リスト `g` と始点 `s` を受け取り、毎回距離を初期化して返す。始点は 0、到達できない頂点は `inf`。

```cpp
vvi g(4);
g[0].push_back(1); // 有向辺 0 -> 1。無向辺なら逆向きにも追加
g[1].push_back(2);
vi dist = bfs(g,0);
o(dist[2]); // 2
o(dist[3] == inf); // 1
dist = bfs(g,2);
o(dist[0] == inf); // 1
```

## 計算量

$n$ 頂点 $m$ 辺で時間 $O(n+m)$、追加空間 $O(n)$。最初にキューに入れるときに距離を確定するので、同じ頂点を 2 回入れない。

## コード

```cpp
vi bfs(const vvi &g,ll s){
    vi dist(g.size(),inf);
    queue<ll> q;
    dist[s] = 0;
    q.push(s);
    while(!q.empty()){
        ll v = q.front();
        q.pop();
        for(auto u:g[v]){
            if(dist[u] != inf) continue;
            dist[u] = dist[v] + 1;
            q.push(u);
        }
    }
    return dist;
}
```
