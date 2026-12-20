# Flow

```cpp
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
```

2部グラフ最小点被覆

```cpp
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
```

```cpp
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
```

```cpp
namespace atcoder {

namespace internal {

template <class T> struct simple_queue {
    std::vector<T> payload;
    int pos = 0;
    void reserve(int n) { payload.reserve(n); }
    int size() const { return int(payload.size()) - pos; }
    bool empty() const { return pos == int(payload.size()); }
    void push(const T& t) { payload.push_back(t); }
    T& front() { return payload[pos]; }
    void clear() {
        payload.clear();
        pos = 0;
    }
    void pop() { pos++; }
};

}  // namespace internal

template <class Cap> struct mf_graph {
  public:
    mf_graph() : _n(0) {}
    explicit mf_graph(int n) : _n(n), g(n) {}

    int add_edge(int from, int to, Cap cap) {
        assert(0 <= from && from < _n);
        assert(0 <= to && to < _n);
        assert(0 <= cap);
        int m = int(pos.size());
        pos.push_back({from, int(g[from].size())});
        int from_id = int(g[from].size());
        int to_id = int(g[to].size());
        if (from == to) to_id++;
        g[from].push_back(_edge{to, to_id, cap});
        g[to].push_back(_edge{from, from_id, 0});
        return m;
    }

    struct edge {
        int from, to;
        Cap cap, flow;
    };

    edge get_edge(int i) {
        int m = int(pos.size());
        assert(0 <= i && i < m);
        auto _e = g[pos[i].first][pos[i].second];
        auto _re = g[_e.to][_e.rev];
        return edge{pos[i].first, _e.to, _e.cap + _re.cap, _re.cap};
    }
    std::vector<edge> edges() {
        int m = int(pos.size());
        std::vector<edge> result;
        for (int i = 0; i < m; i++) {
            result.push_back(get_edge(i));
        }
        return result;
    }
    void change_edge(int i, Cap new_cap, Cap new_flow) {
        int m = int(pos.size());
        assert(0 <= i && i < m);
        assert(0 <= new_flow && new_flow <= new_cap);
        auto& _e = g[pos[i].first][pos[i].second];
        auto& _re = g[_e.to][_e.rev];
        _e.cap = new_cap - new_flow;
        _re.cap = new_flow;
    }

    Cap flow(int s, int t) {
        return flow(s, t, std::numeric_limits<Cap>::max());
    }
    Cap flow(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < _n);
        assert(0 <= t && t < _n);
        assert(s != t);

        std::vector<int> level(_n), iter(_n);
        internal::simple_queue<int> que;

        auto bfs = [&]() {
            std::fill(level.begin(), level.end(), -1);
            level[s] = 0;
            que.clear();
            que.push(s);
            while (!que.empty()) {
                int v = que.front();
                que.pop();
                for (auto e : g[v]) {
                    if (e.cap == 0 || level[e.to] >= 0) continue;
                    level[e.to] = level[v] + 1;
                    if (e.to == t) return;
                    que.push(e.to);
                }
            }
        };
        auto dfs = [&](auto self, int v, Cap up) {
            if (v == s) return up;
            Cap res = 0;
            int level_v = level[v];
            for (int& i = iter[v]; i < int(g[v].size()); i++) {
                _edge& e = g[v][i];
                if (level_v <= level[e.to] || g[e.to][e.rev].cap == 0) continue;
                Cap d =
                    self(self, e.to, std::min(up - res, g[e.to][e.rev].cap));
                if (d <= 0) continue;
                g[v][i].cap += d;
                g[e.to][e.rev].cap -= d;
                res += d;
                if (res == up) return res;
            }
            level[v] = _n;
            return res;
        };

        Cap flow = 0;
        while (flow < flow_limit) {
            bfs();
            if (level[t] == -1) break;
            std::fill(iter.begin(), iter.end(), 0);
            Cap f = dfs(dfs, t, flow_limit - flow);
            if (!f) break;
            flow += f;
        }
        return flow;
    }

    std::vector<bool> min_cut(int s) {
        std::vector<bool> visited(_n);
        internal::simple_queue<int> que;
        que.push(s);
        while (!que.empty()) {
            int p = que.front();
            que.pop();
            visited[p] = true;
            for (auto e : g[p]) {
                if (e.cap && !visited[e.to]) {
                    visited[e.to] = true;
                    que.push(e.to);
                }
            }
        }
        return visited;
    }

  private:
    int _n;
    struct _edge {
        int to, rev;
        Cap cap;
    };
    std::vector<std::pair<int, int>> pos;
    std::vector<std::vector<_edge>> g;
};

}  // namespace atcoder
using namespace atcoder;

void solve(ll n,ll m){
	
    ll s = n+m,t = s+1;
    mf_graph<ll> graph(n+m+2);
    vi b(m),r(n);
    in(b);in(r);
    rep(i,n){
        rep(j,m){
            if(__gcd(b[j],r[i])!=1) graph.add_edge(i,j+n,1);
        }
    }
    rep(i,n) graph.add_edge(s,i,1);
    rep(i,m) graph.add_edge(i+n,t,1);
    cout << graph.flow(s,t) << endl;   
}

int main(){
    ll n,m;
    in(n,m);
    while(n){
        solve(m,n);
        in(n,m);
    }
}

```
