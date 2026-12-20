# Diameter And Centroid

## 使い方

木の直径の両端と、全頂点への距離の最大値を最小にする **中心** を求める。`midd()` が返すのは直径の中点に最も近い頂点。頂点を除いた後の成分の大きさで決まる [重心](centroid_decomposition.md) とは異なる場合がある。

[デフォルト](../snippets/default.md) の `<bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`vvi`、`pa`、`rep` を使う。`g` は頂点番号が 0 始まりの空でない重みなし無向木の隣接リスト。第 2 引数は最初の BFS の始点で、任意の頂点を指定できる。

```cpp
vvi g = {{1},{0,2},{1,3},{2}};
tree t(g,0);
auto [l,r] = t.l_r();  // この例では (3,0)
ll d = t.ldist[r];     // 直径の長さは 3 辺
vi center = t.midd();  // {1,2}
```

- `dist[v]`、`ldist[v]`、`rdist[v]` はそれぞれ始点、`l`、`r` からの距離。直径が複数あればそのうち 1 本を選ぶ。
- `sdist[v] = ldist[v] + rdist[v]` が直径の長さと等しい頂点が、選んだ直径上にある。
- `midd()` は直径の長さが偶数なら 1 頂点、奇数なら 2 頂点を頂点番号の昇順で返す。単頂点では `l = r = 0`、中心は `{0}`。

例えばパス `0-1-2-3-4` の頂点 1 に葉を 3 枚足すと、中心は 2、重心は 1 になる。

## 計算量

構築は時間・領域ともに $O(n)$。`l_r()` は $O(1)$、`midd()` は呼ぶたびに $O(n)$ 時間。

## コード

```cpp
//tree
struct tree{
    ll n,root,l,r;
    vvi g,dp;
    vi dist,ldist,rdist,sdist;
    tree(const vvi &G,ll root_) : n(G.size()),root(root_),g(G){
        auto bfs = [&](ll s,vi &d)->ll{
            d.assign(n,-1);
            queue<ll> q;
            q.push(s);
            d[s] = 0;
            ll v = s;
            while(!q.empty()){
                v = q.front();
                q.pop();
                for(auto u:g[v]){
                    if(d[u] != -1) continue;
                    d[u] = d[v] + 1;
                    q.push(u);
                }
            }
            return v;
        };
        l = bfs(root,dist);
        r = bfs(l,ldist);
        bfs(r,rdist);
        sdist.resize(n);
        rep(i,n) sdist[i] = rdist[i] + ldist[i];
    }
    pa l_r(){
        return pa(l,r);
    }
    vi midd(){
        vi ok;
        ll dd = rdist[l];
        rep(i,n) if(dd == sdist[i] && abs(rdist[i]-ldist[i]) <= 1) ok.push_back(i);
        return ok;
    }
};
```
