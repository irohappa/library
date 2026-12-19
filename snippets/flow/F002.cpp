#include <atcoder/all>
using namespace atcoder;
using mint = modint998244353;
int main(){
    ll n,m;
    in(n,m);
    ll si = n+2,s = si-2,t = si-1;
    mf_graph<ll> graph(si);
    vvi g(n);
    rep(i,m){
        ll u,v;
        in(u,v);
        --u;--v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vi dist(n,-1);
    function<void(ll,ll)> dfs = [&](ll v,ll pre){
        for(auto u:g[v]){
            if(dist[u] != -1) continue;
            dist[u] = dist[v] + 1;
            dist[u] %= 2;
            dfs(u,v);
        }
        return;
    };
    rep(i,n){
        if(dist[i] != -1) continue;
        dist[i] = 0;
        dfs(i,-1);
    }
    rep(i,n){
        if(dist[i]){
            graph.add_edge(s,i,1);
            for(auto u:g[i]) graph.add_edge(i,u,1);
        }
        else graph.add_edge(i,t,1);
    }
    ll f = graph.flow(s,t);
    o(f);
}
