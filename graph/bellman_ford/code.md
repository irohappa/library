# Bellman–Ford 法（単一始点最短路）

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）の `ll`、`vi`、`pa`、`vp`、`vvp`、`rep`、`chmin`、`inf` を使う。`solve` 内で頂点数 `n >= 1` と 0 始まりの有向グラフ `g` を用意し、辺は `pa(コスト,行き先)` の順に入れる。

```cpp
ll n = 6;
vvp g(n);
g[0].push_back(pa(-3,1));
g[0].push_back(pa(4,2));
g[2].push_back(pa(-2,3));
g[3].push_back(pa(1,2));
g[3].push_back(pa(5,4));
g[5].push_back(pa(-1,5));
// ここに下のコードを貼る
vi d = shortest_path(0);
assert(d == vi({0,-3,-inf,-inf,-inf,inf}));
```

`shortest_path(x)` は始点 `x` からの距離を返す。到達不能なら `inf`、始点から到達できる負閉路を経由して行ける頂点なら `-inf`、それ以外は有限の最短距離になる。例では 2 と 3 を回ってから 4 に行けるので、4 も `-inf`。5 の負の自己ループは始点から届かない。グラフ全体の判定には [負閉路検出](negative_cycle_detection.md) を使う。

最大の辺重みの絶対値を W（辺がなければ 0）とし、`n × W < inf` を仮定する。デフォルトの `inf` は 2^58。各回で更新前の距離から緩和するため、加算する経路は最大 n 辺。

## 計算量

頂点数 n、辺数 m として、時間 O(n(n + m))、追加領域 O(n)。最大 n − 1 回の緩和後、まだ改善できる辺の行き先から幅優先探索で負閉路の影響を広げる。

## コード

```cpp
auto shortest_path = [&](ll x){
    vi d(n,inf);
    d[x] = 0;
    rep(i,n-1){
        vi nd = d;
        bool update = false;
        rep(v,n){
            if(d[v] == inf) continue;
            for(auto [c,u]:g[v]){
                if(chmin(nd[u],d[v]+c)) update = true;
            }
        }
        if(!update) return d;
        d.swap(nd);
    }

    queue<ll> q;
    vi neg(n);
    rep(v,n){
        if(d[v] == inf) continue;
        for(auto [c,u]:g[v]){
            if(neg[u] || d[u] <= d[v]+c) continue;
            neg[u] = 1;
            q.push(u);
        }
    }
    while(!q.empty()){
        ll v = q.front();
        q.pop();
        d[v] = -inf;
        for(auto [c,u]:g[v]){
            if(neg[u]) continue;
            neg[u] = 1;
            q.push(u);
        }
    }
    return d;
};
```
