# Lambda

## 使い方

0 始まりの無向木で、根から各頂点までの辺数を求める。辺は両方向に追加する。
[デフォルトのテンプレート](../../snippets/default.md) の `#include <bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`vvi` を使う。マクロは不要。使用例の出力には `o` を使う。

`solve` の中で `g` と `dist` を用意し、コメントの位置に下のラムダ式を貼る。引数は現在の頂点、親の順。根の親は `-1` とする。

```cpp
ll n = 4;
vvi g = {{1},{0,2,3},{1},{1}};
vi dist(n,-1);
ll root = 2;
dist[root] = 0;
// ここに下の dfs を貼る
dfs(root,-1);
o(dist); // 2 1 0 2
```

親への辺だけを飛ばすので、閉路や多重辺のあるグラフには使えない。森では根の連結成分だけを探索し、他の頂点の距離は `-1` のまま。根を変えるときは `dist.assign(n,-1);` で初期化し、新しい根の距離を 0 にする。

## 計算量

$N$ 頂点の木で時間 $O(N)$、距離配列に $O(N)$、再帰スタックに $O(H+1)$（$H$ は根からの最大距離）。一本道のような深い木ではスタックオーバーフローに注意。

## コード

```cpp
function<void(ll,ll)> dfs = [&](ll v,ll pre){
    for(auto u:g[v]){
        if(u == pre) continue;
        dist[u] = dist[v] + 1;
        dfs(u,v);
    }
};
```
