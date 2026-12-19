vi suffix_arry(string s){
        ll n = s.size(),k=1;
        vi temp(n+1), rank(n+1), tmp(n+1), sa(n+1);
        rep(i,n+1){
            sa[i] = i;
            rank[i] = (i < n ? s[i] : -1);
        }
        function<bool(int,int)> comp = [&](int i,int j){
            if(rank[i] != rank[j]) return rank[i] < rank[j];
            ll ri = ((i + k) <= n ? rank[i+k] : -1);
            ll rj = ((j + k) <= n ? rank[j+k] : -1);
            return ri < rj;
        };
        for(k = 1; k <= n; k *= 2){
            sort(all(sa),comp);
            tmp[sa[0]] = 0;
            for(ll i = 1; i <= n; ++i){
                tmp[sa[i]] = tmp[sa[i-1]];
                if(comp(sa[i-1],sa[i])) ++tmp[sa[i]];
            }
            rep(i,n+1) rank[i] = tmp[i];
        }
        return sa;
    }
