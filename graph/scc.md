# SCC

## 使い方

0 始まりの有向グラフを強連結成分に分解する。[デフォルトのテンプレート](../snippets/default.md)（C++20）の `#include <bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`vvi`、`rep`、`rrep`、`sz`、`pb`、`eb` を使う。

```cpp
vvi g = {{1},{0,2,3},{3},{2,4},{}};
strongly_connected_components sc(g);
assert(sc.size() == 3);
assert(sc[0] == sc[1] && sc[1] < sc[2]);
assert(sc[2] == sc[3] && sc[3] < sc[4]);

// 各成分を 1 頂点に縮約し、同じ行き先は 1 回だけ追加する
vvi dag(sc.size());
vi last(sc.size(),-1);
rep(i,sc.size()){
    for(auto v:sc.ans[i]) for(auto u:g[v]){
        ll j = sc[u];
        if(i == j || last[j] == i) continue;
        last[j] = i;
        dag[i].pb(j);
    }
}
assert(dag == vvi({{1},{2},{}}));
```

- `sc.size()` は成分数、`sc[v]`（`sc.scc[v]`）は頂点 v の成分番号、`sc.ans[i]` は成分 i の頂点一覧。番号は 0 始まり。
- 異なる成分を結ぶ辺 v → u では `sc[v] < sc[u]` になる。縮約グラフは DAG なので、番号順に DP できる。

## 計算量

頂点数を n、辺数を m として、強連結成分分解と上の縮約グラフの構築はそれぞれ時間 O(n+m)、追加空間 O(n+m)。成分番号の取得は O(1)。

## コード

```cpp
struct strongly_connected_components{
    vvi ans;
    vi scc;

    strongly_connected_components(const vvi &g){
        ll n = sz(g);
        vvi rg(n);
        rep(v,n) for(auto u:g[v]) rg[u].pb(v);

        // 行き先をすべて調べ終わった順に記録する
        vi used(n),now(n),t,st;
        rep(i,n){
            if(used[i]) continue;
            used[i] = 1;
            st.pb(i);
            while(!st.empty()){
                ll v = st.back();
                if(now[v] == sz(g[v])){
                    t.pb(v);
                    st.pop_back();
                    continue;
                }
                ll u = g[v][now[v]++];
                if(used[u]) continue;
                used[u] = 1;
                st.pb(u);
            }
        }

        // 帰りがけ順の逆から逆辺をたどる
        scc.assign(n,-1);
        rrep(i,n){
            if(scc[t[i]] != -1) continue;
            ll k = sz(ans);
            ans.eb();
            scc[t[i]] = k;
            st.pb(t[i]);
            while(!st.empty()){
                ll v = st.back();
                st.pop_back();
                ans.back().pb(v);
                for(auto u:rg[v]){
                    if(scc[u] != -1) continue;
                    scc[u] = k;
                    st.pb(u);
                }
            }
        }
    }

    ll operator[](ll v) const{
        return scc[v];
    }
    ll size() const{
        return sz(ans);
    }
};
```
