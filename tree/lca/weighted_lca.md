# Weighted LCA

[LCA](README.md) に経路上の最大辺重みの問い合わせを加えた版。辺は **(重み, 行き先)** の順で入れる。負の重みも使える。

## 使い方

[デフォルト](../../snippets/default.md)（C++20、ACL）で、実装は `solve` の前、例は `solve` の中に貼る。`#include <bits/stdc++.h>`、`using namespace std;`、型 `ll`、`vi`、`vvi`、`pa`、`vp`、`vvp` とマクロ `rep`、`rrep` を使う。頂点番号は 0 始まりで、1 頂点以上の連結な無向木を渡す。

```cpp
vvp g(5);
auto add = [&](ll v,ll u,ll c){
    g[v].push_back(pa(c,u));
    g[u].push_back(pa(c,v));
};
add(2,0,4); add(2,1,3); add(1,3,-5); add(1,4,-2);
cost_tree t(g,2,5); // 根は 2、第 3 引数は頂点数
assert(t.lca(3,4) == 1);
assert(t.lca(0,4) == 2);
assert(t.la(3,2) == 2); // 2 辺上の祖先
assert(t.la(3,3) == -1);
assert(t.distance(3) == 2); // 根からの辺数
assert(t.max_edge(3,4) == -2);
t.Subtree();
assert(t.subtree[1] == 3);
auto d = t.sol_distance(3);
assert(d[0] == 2); // 3 から 0 への重みの和
```

`par[root]` は根自身。`la(v,0)` は `v`、指定した段数が負または深さを超える場合は `-1` を返す。`max_edge(v,v)` は辺がないので `numeric_limits<ll>::lowest()` を返す。`sol_distance` の経路和は `ll` に収まる範囲で使う。

## 計算量

- 前処理と記憶領域は O(n log n)。
- `lca`、`la`、`max_edge` は 1 回 O(log n)、`distance` は O(1)。
- `Subtree` と `sol_distance` はそれぞれ 1 回 O(n)。

## コード

```cpp
struct cost_tree{
    ll n,root,height,edge;
    vvp g;
    vvi dp,cost;
    vi par,dist,subtree,sol_dist,order;

    cost_tree(const vvp &G,ll root_,ll N) : n(G.size()),root(root_),height(1),g(G){
        assert(n == N);
        while((1LL<<height) < n) ++height;
        dp.assign(n,vi(height));
        cost.assign(n,vi(height,numeric_limits<ll>::lowest()));
        par.resize(n);
        dist.assign(n,-1);
        dp[root][0] = par[root] = root;
        dist[root] = 0;
        order.push_back(root);
        rep(i,n){
            ll v = order[i];
            for(auto [c,u]:g[v]){
                if(dist[u] != -1) continue;
                dist[u] = dist[v] + 1;
                dp[u][0] = par[u] = v;
                cost[u][0] = c;
                order.push_back(u);
            }
        }
        edge = order.back();
        rep(k,1,height){
            rep(v,n){
                ll p = dp[v][k-1];
                dp[v][k] = dp[p][k-1];
                cost[v][k] = max(cost[v][k-1],cost[p][k-1]);
            }
        }
    }

    ll la(ll x,ll d) const{
        if(d < 0 || dist[x] < d) return -1;
        rep(k,height){
            if(d>>k & 1) x = dp[x][k];
        }
        return x;
    }

    ll lca(ll x,ll y) const{
        if(dist[x] < dist[y]) swap(x,y);
        x = la(x,dist[x]-dist[y]);
        if(x == y) return x;
        rrep(k,height){
            if(dp[x][k] == dp[y][k]) continue;
            x = dp[x][k];
            y = dp[y][k];
        }
        return par[x];
    }

    ll max_edge(ll x,ll y) const{
        ll p = lca(x,y),ans = numeric_limits<ll>::lowest();
        for(ll v:{x,y}){
            ll d = dist[v]-dist[p];
            rep(k,height){
                if(!(d>>k & 1)) continue;
                ans = max(ans,cost[v][k]);
                v = dp[v][k];
            }
        }
        return ans;
    }

    ll distance(ll x) const{
        return dist[x];
    }

    void Subtree(){
        subtree.assign(n,1);
        rrep(i,1,n){
            ll v = order[i];
            subtree[par[v]] += subtree[v];
        }
    }

    vi sol_distance(ll x){
        sol_dist.assign(n,0);
        vp st = {pa(x,-1)};
        while(!st.empty()){
            auto [v,pre] = st.back();
            st.pop_back();
            for(auto [c,u]:g[v]){
                if(u == pre) continue;
                sol_dist[u] = sol_dist[v] + c;
                st.emplace_back(u,v);
            }
        }
        return sol_dist;
    }

    vi sol_distace(ll x){ // 旧名
        return sol_distance(x);
    }
};
```
