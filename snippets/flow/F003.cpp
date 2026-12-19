#include <atcoder/all>
using namespace atcoder;
using mint = modint998244353;
int main(){
    ll h,w;
    in(h,w);
    ll si = h*w*2+2,s = si-2,t = si-1;
    mf_graph<ll> graph(si);
    vs st(h);
    rep(i,h) in(st[i]);
    auto xyx = [&](ll i,ll j){
        return (i*w+j);
    };
    function<bool(ll,ll)> mc = [&](ll nh,ll nw){
    if(nh<0 || nw<0 || h<=nh || w<=nw) return true;
    else return false;
    };
    rep(i,h)rep(j,w){
        ll id = xyx(i,j);
        if(st[i][j] == 'X') graph.add_edge(s,id,inf);
        graph.add_edge(id+h*w,id,1);
        rep(x,4){
            ll ni = i+dh[x],nj = j+dw[x];
            if(mc(ni,nj)) continue;
            ll nid = xyx(ni,nj);
            graph.add_edge(id,nid+h*w,inf);
            graph.add_edge(nid,id+h*w,inf);
        }
        if(!i || !j || i == h-1 || j == w-1) graph.add_edge(id,t,inf);
    }
    ll f = graph.flow(s,t);
    o((f>=inf?-1:f));
}
