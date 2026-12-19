//tree
struct tree{
    ll n, root, l, r;
    vvi g, dp;
    vi dist,ldist,rdist,sdist;
    tree(vvi G, ll root_) : g(G), root(root_){
        n = g.size();
        dist.resize(n,-1);
        ldist.resize(n,-1);
        rdist.resize(n,-1);
        sdist.resize(n,0);
        queue<ll> q;
        q.push(root);
        dist[root] = 0;
        while(!q.empty()){
            ll v = q.front();
            q.pop();
            for(auto u : g[v]){
                if(dist[u] != -1) continue;
                dist[u] = dist[v] + 1;
                q.push(u);
            }
            l = v;
        }
        q.push(l);
        ldist[l] = 0;
        while(!q.empty()){
            ll v = q.front();
            q.pop();
            for(auto u : g[v]){
                if(ldist[u] != -1) continue;
                ldist[u] = ldist[v] + 1;
                q.push(u);
            }
            r = v;
        }
        q.push(r);
        rdist[r] = 0;
        while(!q.empty()){
            ll v = q.front();
            q.pop();
            for(auto u : g[v]){
                if(rdist[u] != -1) continue;
                rdist[u] = rdist[v] + 1;
                q.push(u);
            }
        }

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
