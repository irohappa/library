struct heavy_light_decomposition{
    ll root,t = 0;
    vi parent,id,head,subtree,depth,vertex;
    heavy_light_decomposition(ll n,ll r,vvi g):root(r){
        parent.resize(n);
        subtree.resize(n);
        id.resize(n);
        head.resize(n);
        depth.resize(n);
        vertex.resize(n);
        dfs1(g,root);
        dfs2(g,root);
    }
    void dfs1(vvi &g,ll v,ll pre = -1){
        parent[v] = pre;
        subtree[v] = 1;
        depth[v] = (pre == -1?0:depth[pre]+1);
        if(!g[v].empty() && g[v][0] == pre) swap(g[v][0],g[v].back());
        for(auto &u:g[v]){
            if(pre==u) continue;
            dfs1(g,u,v);
            subtree[v] += subtree[u];
            if(subtree[u]>subtree[g[v][0]]) swap(u,g[v][0]);
        }
    }
    void dfs2(vvi &g,ll v){
        id[v] = t;
        vertex[t++] = v;
        for(auto u:g[v]){
            if(u != parent[v]){
                if(u == g[v][0]) head[u] = head[v];
                else head[u] = u;
                dfs2(g,u);
            }
        }
    }

    ll level_ancestor(ll v,ll d){
        assert(depth[v]>=d);
        while(depth[head[v]] > d){
        v = parent[head[v]];
        }
        return vertex[id[v] - (depth[v] - d)];
    }

    ll lca(ll u,ll v){
        while(head[u] != head[v]){
            if(id[u] > id[v]) swap(u,v);
            v = parent[head[v]];
        }
        return (id[u] < id[v] ? u:v);
    }

    // u,...,v のuからi個目の頂点
    ll jump(ll u,ll v,ll i){
        int c = lca(u,v);
        int dist = (depth[u] - depth[c]) + (depth[v] - depth[c]);
        if (dist < i) return -1;
        if (i < depth[u] - depth[c]) return level_ancestor(u, depth[u] - i);
        return level_ancestor(v, depth[v] - (dist - i));
    }

    // 頂点 u から v までのパスを区間に分解して関数 f を実行する（非可換対応）
    // f(ll l, ll r, bool is_rev) の形で呼び出される
    template<class F>
    void path_query(ll u, ll v, bool is_edge, const F& f){
        vector<pair<ll, ll>> down;
        while(head[u] != head[v]){
            if(depth[head[u]] > depth[head[v]]){
                // u側を登る（下から上へ ＝ 逆方向）
                f(id[head[u]], id[u] + 1, true);
                u = parent[head[u]];
            }else{
                // v側を登る（上から下へ ＝ 順方向）
                // u->vの順番で処理するために、一旦 down に保存しておく
                down.emplace_back(id[head[v]], id[v] + 1);
                v = parent[head[v]];
            }
        }
        // 同じHeavy Path上に到達
        if(depth[u] < depth[v]){
            // uが上でvが下（順方向）
            f(id[u] + is_edge, id[v] + 1, false);
        } else {
            // uが下でvが上（逆方向）
            f(id[v] + is_edge, id[u] + 1, true);
        }
        // v側のパスをLCAから下へ向かって処理（順方向）
        for(int i = (int)down.size() - 1; i >= 0; i--){
            f(down[i].first, down[i].second, false);
        }
    }
};
