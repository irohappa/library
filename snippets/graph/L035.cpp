auto shortest_path = [&](ll x){
        vi d(n,inf);
        d[x] = 0;
        while(1){
            bool update = false;
            rep(v,n) for(auto t:g[v]){
                ll c = t.first,u = t.second;
                if(d[v] != inf && d[u] > d[v] + c){
                    d[u] = d[v] + c;
                    update = true;
                }
            }
            if(!update) break;
        }
    };
