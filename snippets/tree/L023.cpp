//tree
struct tree{
    ll n, root, height, edge;
    vvi g, dp;
    vi par, dist, subtree, sol_dist;
    tree(vvi G, ll root_) : g(G), root(root_){
        n = g.size();
        height = 0;
        while((1<<height) < n) ++height;
        ++height;
        dp.resize(n,vi(height));
        par.resize(n);
        dist.resize(n,-1);
        queue<ll> q;
        q.push(root);
        dist[root] = 0;
        while(!q.empty()){
            ll v = q.front();
            q.pop();
            for(auto u : g[v]){
                if(dist[u] != -1) continue;
                dist[u] = dist[v] + 1;
                dp[u][0] = par[u] = v;
                q.push(u);
            }
            edge = v;
        }
        for(ll t = 1; t < height; ++t){
            rep(i,n){
                dp[i][t] = dp[dp[i][t-1]][t-1];
            }
        }
    }
    ll lca(ll x, ll y){
        if(dist[x] < dist[y]) swap(x,y);
        rep(k,height){
            if((dist[x]-dist[y])>>k & 1){
                x = dp[x][k];
            }
        }
        if(x == y) return x;
        for(ll i = height-1; i>=0; --i){
            if(dp[x][i] != dp[y][i]){
                x = dp[x][i];
                y = dp[y][i];
            }
        }
        return dp[x][0];
    }
    // level_ancestor vから根に向かってd個上の親
    ll la(ll x,ll d){
        if(dist[x]<d) return -1;
        rep(k,height){
            if(d>>k & 1){
                x = dp[x][k];
            }
        }
        return x;
    }
    // from_root
    ll distance(ll x){
        return dist[x];
    }
    void Subtree(){
        subtree.resize(n,-1);
        subtree_dfs(root);
        return;
    }
    void subtree_dfs(ll v){
        subtree[v] = 1;
        for(auto u:g[v]){
            if(subtree[u] != -1) continue;
            subtree_dfs(u);
            subtree[v] += subtree[u];
        }
        return;
    }
    vi sol_distace(ll v){
        sol_dist.resize(n,-1);
        sol_dist[v] = 0;
        dist_dfs(v,sol_dist);
        return sol_dist;
    }
    void dist_dfs(ll v,vi &sol_dist){
        for(auto u:g[v]){
            if(sol_dist[u]!=-1)continue;
            sol_dist[u] = sol_dist[v] + 1;
            dist_dfs(u,sol_dist);
        }
        return;
    }
};

struct Auxiliary_Tree {
    /* abc340G */
    // 色圧縮済み
    ll n;
    vi col,in,out;
    vvi cvs,prig;
    vvvi g;
    void init(){
        tree tlca(prig,0);
        {
            int k = 0;
            auto dfs = [&](auto dfs, int v, int p=-1) -> void {
              in[v] = k++;
              for (int u : prig[v]) if (u != p) {
                dfs(dfs,u,v);
            }
              out[v] = k;
        };
        dfs(dfs,0);
          }
        rep(c,n){
            vi &vs = cvs[c];
            if(vs.size() == 0) continue;
            sort(all(vs),
            [&](ll a,ll b) { return in[a]<in[b];});
            ll m = vs.size();
            rep(i,m-1){
                vs.push_back(tlca.lca(vs[i],vs[i+1]));
            }
            sort(all(vs),
            [&](ll a,ll b) { return in[a]<in[b];});
            vs.erase(unique(all(vs)),vs.end());
            vi st;
            for(ll v:vs){
                while(!st.empty()){
                    ll p = st.back();
                    if(in[p]<in[v] && in[v]<out[p]) break;
                    st.pop_back();
                }
                if(st.size()) g[c][st.back()].push_back(v);
                st.push_back(v);
            }
        }
    }
    Auxiliary_Tree(vi c,vvi G): prig(G),col(c){
        n = c.size();
        cvs.resize(n);
        rep(i,n) cvs[col[i]].push_back(i);
        in.resize(n);
        out.resize(n);
        init();
    }

};
