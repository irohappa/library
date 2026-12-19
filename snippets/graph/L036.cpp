auto find_negative_lope = [&](){
        vi d(n,0);
        rep(v,n) for(auto t:g[v]){
            ll u = t.second,c = t.first;
            if(d[u]>d[v]+c){
                d[u] = d[v] + c;
                if(v == n-1) return true;
            }
        }
        return false;
    };
