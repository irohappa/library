# Floyd Warshall

## 使い方

GNU C++20 の [デフォルト](../snippets/default.md) を使う。`#include <bits/stdc++.h>`、`using namespace std;`、`ll = long long`、`vi = vector<ll>`、`vvi = vector<vi>`、マクロ `rep`、`sz`、関数 `chmin`、定数 `inf = 1LL << 58` が必要。

頂点は 0-indexed。距離行列をすべて `inf` で初期化し、有向辺 v → u のコスト c を `chmin(dist[v][u],c)` で入れる。多重辺は最小値を残す。無向辺は両方向に入れる。

```cpp
ll n = 5;
vvi dist(n,vi(n,inf));
chmin(dist[0][1],4LL);
chmin(dist[0][1],3LL);
chmin(dist[1][2],-5LL);
chmin(dist[2][3],1LL);
chmin(dist[3][3],-1LL);
floyd_warshall(dist);
assert(dist[0][2] == -2);
assert(dist[2][0] == inf);  // 到達不能
assert(dist[0][3] == -inf); // 負閉路を通れる
assert(dist[4][4] == 0);
```

呼び出し後の `dist[i][j]` は i から j への最短距離。到達不能なら `inf`、途中で負閉路を何度でも回ってから j に行けるなら `-inf` になる。どこかに負閉路があるかは、`dist[v][v] < 0` となる v があるかで判定できる。

辺のコストの絶対値の最大を C として、`n × C < inf` を満たす範囲で使う。これで単純路のコストと ±`inf` を区別できる。負閉路で値が小さくなり続ける場合も、更新のたびに下限を `-inf` にして `ll` のオーバーフローを防ぐ。

## 計算量

時間 O(n³)、距離行列に O(n²)、追加領域 O(1)。

## コード

```cpp
void floyd_warshall(vvi &dist){
    ll n = sz(dist);
    rep(i,n) chmin(dist[i][i],0LL); // 負の自己ループは残す
    rep(k,n) rep(i,n) rep(j,n){
        if(dist[i][k] == inf || dist[k][j] == inf) continue;
        chmin(dist[i][j],max(-inf,dist[i][k]+dist[k][j]));
    }
    rep(k,n){
        if(dist[k][k] >= 0) continue;
        rep(i,n) rep(j,n){
            if(dist[i][k] == inf || dist[k][j] == inf) continue;
            dist[i][j] = -inf;
        }
    }
}
```
