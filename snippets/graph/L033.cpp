auto daik = [&](){
        priority_queue<tuple<ll,ll>,vector<tuple<ll,ll>>,greater<tuple<ll,ll>>> q;
        q.push({0,0});
        while(!q.empty()){
            ll v,vc;
            tie(vc,v) = q.top();
            q.pop();
            if(dist[v]<=vc) continue;
            dist[v] = vc;
            for(auto to:g[v]){
                auto u = to.second;
                auto uc = to.first;
                if(dist[u]<=vc+uc) continue;
                q.push({vc+uc,u});
            }
        }
        return;
    };
