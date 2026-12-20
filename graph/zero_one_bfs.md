# Zero One BFS

辺のコストが 0 または 1 のとき、始点から各頂点への最短距離を求める。コスト 0 の移動先は deque の先頭、1 の移動先は末尾に入れる。

## 使い方

[デフォルト](../snippets/default.md)（C++20、ACL）の `solve()` の前にコードを、`solve()` の中に例を貼る。`#include <bits/stdc++.h>`、`using namespace std;`、型 `ll,vi,vvi,vs,pa,vp,vvp,tu`、マクロ `rep`、定数 `inf,dh,dw` を使う。出力は `o` を使う。

頂点番号とマスの座標は 0 始まり。始点の距離は 0、到達できない場所は `inf`。呼び出すたびに距離を初期化する。

```cpp
// 上下左右に移動。'#' は壁、'1' に入るときだけコスト 1。
vs s = {".1.",".#1","..."};
vvi dist = zero_one_bfs(s,0,0);
o(dist[0][2]); // 1
o(dist[2][2]); // 0

// 有向辺は pa(コスト,行き先)。無向辺なら逆向きにも追加する。
vvp g(4);
g[0].push_back(pa(1,1));
g[0].push_back(pa(0,2));
g[2].push_back(pa(0,1));
vi d = zero_one_bfs(g,0);
o(d[1]); // 0 (0 -> 2 -> 1)
o(d[3] == inf); // 1
```

グリッドは空でない長方形とし、始点には壁以外のマスを指定する。問題に合わせて壁の判定と `uc` の式を変える。始点自身のコストは数えない。

## 計算量

- $h$ 行 $w$ 列のグリッドは時間・追加空間ともに $O(hw)$。
- $n$ 頂点 $m$ 辺のグラフは時間 $O(n+m)$、追加空間 $O(n)$。各頂点の距離が更新されるのは、最初の発見と 1 小さい距離への改善の高々 2 回。

## コード

```cpp
vvi zero_one_bfs(const vs &s,ll sx,ll sy){
    ll h = s.size(),w = s[0].size();
    vvi dist(h,vi(w,inf));
    deque<tu> q;
    dist[sx][sy] = 0;
    q.push_back({0,sx,sy});
    while(!q.empty()){
        auto [vc,x,y] = q.front();
        q.pop_front();
        if(vc != dist[x][y]) continue;
        rep(a,4){
            ll i = x+dh[a],j = y+dw[a];
            if(i < 0 || j < 0 || h <= i || w <= j) continue;
            if(s[i][j] == '#') continue;
            ll uc = (s[i][j] == '1');
            if(dist[i][j] <= vc+uc) continue;
            dist[i][j] = vc+uc;
            if(uc == 0) q.push_front({vc,i,j});
            else q.push_back({vc+1,i,j});
        }
    }
    return dist;
}

vi zero_one_bfs(const vvp &g,ll s){
    vi dist(g.size(),inf);
    deque<pa> q;
    dist[s] = 0;
    q.push_back(pa(0,s));
    while(!q.empty()){
        auto [vc,v] = q.front();
        q.pop_front();
        if(vc != dist[v]) continue;
        for(auto [uc,u]:g[v]){
            if(dist[u] <= vc+uc) continue;
            dist[u] = vc+uc;
            if(uc == 0) q.push_front(pa(vc,u));
            else q.push_back(pa(vc+1,u));
        }
    }
    return dist;
}
```
