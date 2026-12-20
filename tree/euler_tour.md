# Euler Tour

## 使い方

GNU C++20 の [デフォルト](../snippets/default.md) に貼る。`<bits/stdc++.h>`、`using namespace std;`、`ll = long long`、`vi = vector<ll>`、`vvi = vector<vi>`、`sz`（ssize）を使う。g は 0-indexed の空でない無向木の隣接リスト。根は省略すると 0。

```cpp
vvi g = {{1,2},{0,3},{0},{1}};
euler_tour t(g,0); // 入る順は 0,1,3,2
assert(t.in[1] == 1 && t.out[1] == 4);
assert(t.dist[3] == 2 && t.par[3] == 1);
assert(t.is_ancestor(1,3));
assert((t.out[1]-t.in[1]+1)/2 == 2); // 部分木の頂点数
```

入るときと出るときに 1 回ずつ時刻を進める。時刻は 0 から 2n−1。根の親は −1、dist は根からの辺数。`is_ancestor(v,u)` は v = u も含む。

- 部分木の全イベントは `[in[v],out[v]+1)`。葉では入る・出るの 2 個。
- 入る位置だけに値を置くなら、部分木の頂点は `[in[v],out[v])`、内部の辺は子に対応させて `[in[v]+1,out[v])` で集計できる。[セグ木での例](segment_tree_on_tree/README.md)

## 計算量

構築時間・空間は O(n)、祖先判定は O(1)。明示的なスタックで隣接リスト順に DFS する。

## コード

```cpp
struct euler_tour{
    vi in,out,dist,par;

    euler_tour(const vvi &g,ll root = 0):
        in(sz(g)),out(sz(g)),dist(sz(g)),par(sz(g),-1){
        vi st = {root},now(sz(g));
        ll t = 0;
        in[root] = t++;
        while(!st.empty()){
            ll v = st.back();
            if(now[v] == sz(g[v])){
                out[v] = t++;
                st.pop_back();
                continue;
            }
            ll u = g[v][now[v]++];
            if(u == par[v]) continue;
            par[u] = v;
            dist[u] = dist[v] + 1;
            in[u] = t++;
            st.push_back(u);
        }
    }

    bool is_ancestor(ll v,ll u) const{
        return in[v] <= in[u] && in[u] < out[v];
    }
};
```
