# Grid

上下左右への移動がすべて 1 歩のとき、始点から各マスまでの最小歩数を求める。移動コストが 0 と 1 の場合は [0-1 BFS](../zero_one_bfs.md) を使う。

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）の `solve()` の前にコードを、`solve()` の中に例を貼る。`#include <bits/stdc++.h>`、`using namespace std;`、型 `ll,vi,vvi,vs`、マクロ `rep`、定数 `inf,dh,dw`、例では出力関数 `o` を使う。

`s` は空でない長方形のグリッド。`bfs(s,sx,sy)` に 0 始まりの行番号と列番号を渡す。始点はグリッド内の壁以外のマスにする。距離は毎回初期化され、始点は 0、壁と到達できないマスは `inf` になる。

```cpp
vs s = {".#.","...","##."};
vvi dist = bfs(s,0,0);
o(dist[0][2]); // 4
o(dist[0][1] == inf); // 1
```

壁の条件を変えるときは `skip` を書き換える。斜めも 1 歩で移動できる場合は `rep(a,8)` にする。

## 計算量

$h$ 行 $w$ 列で時間・追加空間ともに $O(hw)$。各マスをキューに入れるのは高々 1 回。

## コード

```cpp
vvi bfs(const vs &s,ll sx,ll sy){
    struct point{ ll i,j; };
    ll h = s.size(),w = s[0].size();
    vvi dist(h,vi(w,inf));
    auto skip = [&](point v){
        return s[v.i][v.j] == '#';
    };
    queue<point> q;
    dist[sx][sy] = 0;
    q.push({sx,sy});
    while(!q.empty()){
        point v = q.front();
        q.pop();
        rep(a,4){
            point u = v;
            u.i += dh[a];
            u.j += dw[a];
            if(u.i < 0 || u.j < 0 || h <= u.i || w <= u.j) continue;
            if(skip(u)) continue;
            if(dist[u.i][u.j] != inf) continue;
            dist[u.i][u.j] = dist[v.i][v.j] + 1;
            q.push(u);
        }
    }
    return dist;
}
```
