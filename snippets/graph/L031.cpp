auto bfs = [&](ll x){
        queue<tuple<ll,ll>> q;
        q.push({0,x});
        while(!q.empty()){
            ll v,c;
            tie(c,v) = q.front();
            q.pop();
            if(dist[v] <= c) continue;
            dist[v] = c;
            ++c;
            for(auto u:g[v]){
                if(dist[u] <= c) continue;
                q.push({c,u});
            }
        }
    return ;
    };
