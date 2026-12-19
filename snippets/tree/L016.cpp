struct cost_tree{
    ll n, root, height, edge;
    vvi  dp,cost;
    vvp g;
    vi par, dist, subtree, sol_dist;
    cost_tree(vvp G, ll root_,ll N) : g(G), root(root_){
        n = N;
        height = 0;
        while((1<<height) < n) ++height;
        ++height;
        dp.resize(n,vi(height));
        cost.resize(n,vi(height,inf));
        par.resize(n);
        dist.resize(n,-1);
        queue<ll> q;
        q.push(root);
        dist[root] = 0;
        while(!q.empty()){
            ll v = q.front();
            q.pop();
            for(auto to : g[v]){
                ll c,u;
                tie(c,u) = to;
                if(dist[u] != -1) continue;
                dist[u] = dist[v] + 1;
                dp[u][0] = par[u] = v;
                cost[u][0] = c;
                q.push(u);
            }
            edge = v;
        }

        for(ll t = 1; t < height; ++t){
            rep(i,n){
                dp[i][t] = dp[dp[i][t-1]][t-1];
                cost[i][t] = max(cost[i][t-1],cost[dp[i][t-1]][t-1]);
            }
        }
    }
    ll lca(ll x, ll y){
        ll c = 0;
        if(dist[x] < dist[y]) swap(x,y);
        rep(k,height){
            if((dist[x]-dist[y])>>k & 1){
                c = max(c,cost[x][k]);
                x = dp[x][k];
            }
        }
        if(x == y) return x;
        for(ll i = height-1; i>=0; --i){
            if(dp[x][i] != dp[y][i]){
                                c = max({c,cost[x][i],cost[y][i]});
                x = dp[x][i];
                y = dp[y][i];

            }
        }
        c = max({c,cost[x][0],cost[y][0]});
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
        for(auto to:g[v]){
            ll c,u;
            tie(c,u) = to;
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
        for(auto to:g[v]){
            ll c,u;
            tie(c,u) = to;
            if(sol_dist[u]!=-1)continue;
            sol_dist[u] = sol_dist[v] + c;
            dist_dfs(u,sol_dist);
        }
        return;
    }
};
