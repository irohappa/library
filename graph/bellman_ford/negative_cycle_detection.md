# 負閉路検出

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）の `ll`、`vi`、`pa`、`vp`、`vvp`、`rep`、`chmin`、`inf` を使う。`solve` 内で頂点数 `n >= 1` と 0 始まりの有向グラフ `g` を用意し、辺は `pa(コスト,行き先)` の順に入れる。

```cpp
ll n = 4;
vvp g(n);
g[0].push_back(pa(-1,1));
g[2].push_back(pa(-3,3));
g[3].push_back(pa(2,2));
// ここに下のコードを貼る
assert(find_negative_cycle());  // グラフ全体では 2 → 3 → 2 が負閉路
assert(!find_negative_cycle(0)); // 0 からは届かない
assert(find_negative_cycle(2));
```

`find_negative_cycle()` は全頂点を距離 0 で初期化し、どこかに負閉路があれば `true` を返す。`find_negative_cycle(x)` は始点 `x` から届く負閉路だけを調べる。省略時の `-1` は全体判定を表す。負閉路の影響を受ける頂点を列挙するには [単一始点最短路](code.md) の戻り値が `-inf` になる頂点を調べる。

最大の辺重みの絶対値を W（辺がなければ 0）とし、`n × W < inf` を仮定する。デフォルトの `inf` は 2^58。各回で更新前の距離から緩和するため、加算する経路は最大 n 辺。

## 計算量

頂点数 n、辺数 m として、時間 O(n(n + m))、追加領域 O(n)。負閉路がなければ最短路は n − 1 辺以内に収まるので、n 回目にも更新があれば負閉路がある。

## コード

```cpp
auto find_negative_cycle = [&](ll x = -1){
    vi d(n,0);
    if(x != -1){
        d.assign(n,inf);
        d[x] = 0;
    }
    rep(i,n){
        vi nd = d;
        bool update = false;
        rep(v,n){
            if(d[v] == inf) continue;
            for(auto [c,u]:g[v]){
                if(chmin(nd[u],d[v]+c)) update = true;
            }
        }
        if(!update) return false;
        d.swap(nd);
    }
    return true;
};
```
