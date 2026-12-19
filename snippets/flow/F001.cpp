#include <atcoder/all>
using namespace atcoder;
using mint = modint998244353;
int main(){
    ll n,m;
    in(n,m);
    ll si = n+m+2,s = si-2,t = si-1;
    mf_graph<ll> graph(si);
    rep(i,m){

    }
    rep(i,n) graph.add_edge(s,i,1);
    rep(i,n) graph.add_edge(i+n,t,1);
    ll f = graph.flow(s,t);

}
