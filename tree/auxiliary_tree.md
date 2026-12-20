# Auxiliary Tree

色ごとに、その色の頂点と分岐点（LCA）だけを残した木を作る。途中の頂点を飛ばすので、補助木の 1 辺は元の木の 1 本のパスに対応する。

## 使い方

[デフォルト](../snippets/default.md)（C++20）の `solve()` の前に [LCA](lca/README.md) の `struct tree`、下の `struct Auxiliary_Tree` の順に貼る。使用例は `solve()` の中に書く。

`#include <bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`vvi`、`rep`、`rrep`、`all` を使う。使用例の `o` はデフォルトの出力関数。

`G` は根を 0 とする非空の無向木の隣接リスト。頂点番号と色はともに 0 始まりで、`0 <= col[v] < n` とする。

```cpp
// 0 - 1 - 2 と 0 - 3。色 1 の頂点は 2,3 で、LCA は 0。
vvi G = {{1,3},{0,2},{1},{0}};
vi col = {0,0,1,1};
Auxiliary_Tree t(col,G);
ll c = 1;
if(!t.cvs[c].empty()){
    ll root = t.cvs[c].front(); // 0
    o(t.g[c][root]); // 2 3
}
```

- `cvs[c]` は補助木の頂点を元の木の DFS 行きがけ順に並べたもの。色が存在しなければ空。元から色 `c` の頂点かどうかは `col[v] == c` で判定する。
- `g[c][v]` は補助木での子の一覧。キーも子も元の頂点番号で、葉の子の一覧は空。下から DP するときは `cvs[c]` を逆順にたどる。

## 計算量

色 `c` の頂点が $k>0$ 個なら、DFS 順で隣り合う頂点の LCA を加えても最大 $2k-1$ 頂点。全色合計で構築時間は $O(n\log n)$、構築中の空間は LCA を含めて $O(n\log n)$、構築後の空間は $O(n)$。子の一覧の取得は `map` を使うため $O(\log(k+1))$、列挙にはさらに子の数だけかかる。

## コード

```cpp
struct Auxiliary_Tree{
    ll n;
    vi col,in,out;
    vvi cvs;
    vector<map<ll,vi>> g;

    Auxiliary_Tree(const vi &col_,const vvi &G)
        : n(G.size()),col(col_),in(n),out(n),cvs(n),g(n){
        tree t(G,0);
        ll timer = 0;
        vi st = {0};
        while(!st.empty()){
            ll v = st.back();
            st.pop_back();
            if(v < 0){
                out[~v] = timer;
                continue;
            }
            in[v] = timer++;
            cvs[col[v]].push_back(v);
            st.push_back(~v); // 帰りがけ
            rrep(i,G[v].size()){
                ll u = G[v][i];
                if(u == t.par[v]) continue;
                st.push_back(u);
            }
        }

        rep(c,n){
            vi &vs = cvs[c];
            if(vs.empty()) continue;
            ll m = vs.size();
            rep(i,m-1){
                vs.push_back(t.lca(vs[i],vs[i+1]));
            }
            sort(all(vs),[&](ll a,ll b){ return in[a] < in[b]; });
            vs.erase(unique(all(vs)),vs.end());

            st.clear();
            for(auto v:vs){
                // 直前までの頂点のうち、v の最も近い祖先を親にする。
                while(!st.empty() && out[st.back()] <= in[v]) st.pop_back();
                g[c].try_emplace(v);
                if(!st.empty()) g[c][st.back()].push_back(v);
                st.push_back(v);
            }
        }
    }
};
```

## 使用した問題

- [ABC340 G - Leaf Color](https://atcoder.jp/contests/abc340/tasks/abc340_g)（未AC）
