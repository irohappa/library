# Heavy Light Decomposition

## 使い方

GNU C++20 の [デフォルト](../snippets/default.md) を使う。`#include <bits/stdc++.h>`、`using namespace std;`、型 `ll = long long`、`vi = vector<ll>`、`vvi = vector<vi>`、`pa = pair<ll,ll>`、`vp = vector<pa>` とマクロ `rep`、`rrep`、`sz`、`pb`、`eb`、`fi`、`se` が必要。`sz` は `ssize` を使う。

頂点は 0-indexed。`g` は頂点数 `n >= 1` の無向木の隣接リスト。根は任意に選べる。

```cpp
vvi g = {{1},{0,2,3},{1},{1,4},{3}};
heavy_light_decomposition h(sz(g),2,g);
assert(h.lca(0,4) == 1);
assert(h.level_ancestor(4,1) == 1); // 根からの深さが 1 の祖先
assert(h.jump(0,4,2) == 3); // 0 から 4 に向かって 2 辺進む

vi path;
h.path_query(0,4,false,[&](ll l,ll r,bool rev){
    if(rev){
        rrep(i,l,r) path.pb(h.vertex[i]);
    }else{
        rep(i,l,r) path.pb(h.vertex[i]);
    }
});
assert(path == vi({0,1,3,4}));

auto [l,r] = h.subtree_range(3);
assert(r-l == 2); // 頂点 3,4
```

- `id[v]` は頂点 v の配列上の位置、`vertex[i]` はその逆。根の深さは 0、親は -1。`jump(u,v,i)` は i が 0 なら u、パスの範囲外なら -1 を返す。
- `path_query(u,v,is_edge,f)` は u から v の順に半開区間 `[l,r)` を渡す。`rev` が真なら区間内を逆順に読む。
- `subtree_range(v)` は v 自身を含む部分木の半開区間を返す。右端は `id[v]+subtree[v]`。
- 辺の値は子の位置に置く。`is_edge = true` でパスでは LCA の位置、部分木では v の位置を除く。同一頂点間の辺パスでは f を呼ばない。葉の辺の部分木は空区間になる。

## 計算量

構築時間・空間は O(n)。部分木の区間取得は O(1)。LCA、祖先取得、jump、パス分解は各 O(log n)。パス分解では別途 O(log n) 回の f の実行時間がかかる。[セグ木と組み合わせる例](hld_with_segment_tree.md) ではパス全体で O(log² n)。

## コード

```cpp
struct heavy_light_decomposition{
    ll root,t = 0;
    vi parent,id,head,subtree,depth,vertex;

    heavy_light_decomposition(ll n,ll r,const vvi &g):
        root(r),parent(n,-1),id(n),head(n),subtree(n,1),depth(n),vertex(n){
        vi order = {root},heavy(n,-1);
        rep(i,n){
            ll v = order[i];
            for(auto u:g[v]){
                if(u == parent[v]) continue;
                parent[u] = v;
                depth[u] = depth[v]+1;
                order.pb(u);
            }
        }
        rrep(i,n){
            ll v = order[i];
            for(auto u:g[v]){
                if(u == parent[v]) continue;
                subtree[v] += subtree[u];
                if(heavy[v] == -1 || subtree[u] > subtree[heavy[v]]) heavy[v] = u;
            }
        }

        // 最大の子を最初にたどる DFS 順に番号を振る
        head[root] = root;
        vi st = {root};
        while(!st.empty()){
            ll v = st.back();
            st.pop_back();
            id[v] = t;
            vertex[t++] = v;
            rrep(i,sz(g[v])){
                ll u = g[v][i];
                if(u == parent[v] || u == heavy[v]) continue;
                head[u] = u;
                st.pb(u);
            }
            if(heavy[v] == -1) continue;
            head[heavy[v]] = head[v];
            st.pb(heavy[v]);
        }
    }

    ll level_ancestor(ll v,ll d) const{
        assert(0 <= d && d <= depth[v]);
        while(depth[head[v]] > d) v = parent[head[v]];
        return vertex[id[v]-(depth[v]-d)];
    }

    ll lca(ll u,ll v) const{
        while(head[u] != head[v]){
            if(depth[head[u]] > depth[head[v]]) swap(u,v);
            v = parent[head[v]];
        }
        return depth[u] < depth[v] ? u : v;
    }

    ll jump(ll u,ll v,ll i) const{
        ll c = lca(u,v);
        ll dist = depth[u]+depth[v]-2*depth[c];
        if(i < 0 || dist < i) return -1;
        if(i < depth[u]-depth[c]) return level_ancestor(u,depth[u]-i);
        return level_ancestor(v,depth[v]-(dist-i));
    }

    pa subtree_range(ll v,bool is_edge = false) const{
        return {id[v]+is_edge,id[v]+subtree[v]};
    }

    template<class F>
    void path_query(ll u,ll v,bool is_edge,const F &f) const{
        vp down;
        while(head[u] != head[v]){
            if(depth[head[u]] > depth[head[v]]){
                f(id[head[u]],id[u]+1,true);
                u = parent[head[u]];
            }else{
                // v 側は LCA に近い区間から処理する
                down.eb(id[head[v]],id[v]+1);
                v = parent[head[v]];
            }
        }
        if(depth[u] < depth[v]){
            f(id[u]+is_edge,id[v]+1,false);
        }else if(u != v || !is_edge){
            f(id[v]+is_edge,id[u]+1,true);
        }
        rrep(i,sz(down)){
            f(down[i].fi,down[i].se,false);
        }
    }
};
```
