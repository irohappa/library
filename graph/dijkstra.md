# Dijkstra

## 使い方

辺のコストがすべて非負のとき、1 つの始点から全頂点への最短距離を求める。負辺がある場合は [Bellman–Ford 法](bellman_ford/) を使う。

[デフォルト](../snippets/default.md)（C++20、ACL）の `ll`、`vi`、`pa`、`vp`、`vvp`、`pq`、`inf`、`chmin` を使う。`solve` 内で 0 始まりの隣接リスト `g` を用意する。有向辺は `pa(コスト,行き先)` の順に入れ、無向辺なら逆向きも追加する。

```cpp
vvp g(4);
g[0].push_back(pa(8,1));
g[0].push_back(pa(3,2));
g[2].push_back(pa(0,1));
// ここに下のコードを貼る
daik(); // 始点は 0
assert(dist == vi({0,3,3,inf}));
daik(2);
assert(dist == vi({inf,0,0,inf}));
```

`daik(x)` は呼び出すたびに `dist` を初期化する。始点 `x` の距離は 0、到達不能なら `inf`。すべての有限な最短距離が `inf`（2^58）未満の範囲で使う。非負の辺だけなので、距離候補が `inf` 以上になるときは足す前に除外できる。

## 計算量

頂点数 n、辺数 m として、1 回の時間 O(n + m log(m + 2))、追加領域 O(n + m)。多重辺も含めて、距離が改善したときだけ優先度付きキューに入れる。

## コード

```cpp
vi dist;
auto daik = [&](ll x = 0){
    dist.assign(g.size(),inf);
    pq<pa> q;
    dist[x] = 0;
    q.push(pa(0,x));
    while(!q.empty()){
        auto [vc,v] = q.top();
        q.pop();
        if(vc != dist[v]) continue;
        for(auto to:g[v]){
            ll uc = to.first,u = to.second;
            if(uc >= inf-vc) continue;
            if(chmin(dist[u],vc+uc)) q.push(pa(dist[u],u));
        }
    }
};
```
