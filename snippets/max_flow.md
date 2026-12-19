# Max Flow

```cpp

#include <atcoder/all>
using namespace atcoder;
using mint = modint998244353;
int main(){
	ll n,m;
    in(n,m);
    mf_graph<ll> graph(n);
    rep(i,m){
        ll u,v,c;
        in(u,v,c);
        --u;--v;
        graph.add_edge(u,v,c);
        graph.add_edge(v,u,c);
    }

    cout << graph.flow(0,n-1) << endl;   
}
```
