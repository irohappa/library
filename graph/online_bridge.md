# Online Bridge

## 使い方

0 始まりの無向グラフに辺を追加する。`ob.cnt` は現在の橋の本数。自己ループと多重辺も追加できる。

[デフォルトのテンプレート](../snippets/default.md)（C++20）の `#include <bits/stdc++.h>`、`using namespace std;`、`ll`、`vi`、`all`、`pb` を使う。

```cpp
OnlineBridge ob(3);
ob.add_edge(0,1);
ob.add_edge(1,2);
assert(ob.cnt == 2);
ob.add_edge(2,0);
assert(ob.cnt == 0);
```

連結成分が異なるときは、小さい方を根付き木としてつなぎ直し、橋を 1 本増やす。同じ連結成分なら、追加した辺で閉路になるパス上の橋を取り除く。

### 辺の削除を逆順に処理する

各削除直後の橋の本数を求める。入力は順に n, m, q、初期の m 辺、削除する q 辺で、頂点は 1 始まり。初期グラフは単純グラフとし、各辺は高々 1 回削除する。提出テンプレートの `V`（`vector`）、`pa`（`pair<ll,ll>`）、`rep`、`in`、`o` を使う。

```cpp
void solve(){
    ll n,m,q;
    cin >> n >> m >> q;
    V<set<pa>> ad(q+1);
    vi ans(q);
    rep(i,m){
        ll u,v;
        in(u,v);
        --u; --v;
        if(u > v) swap(u,v);
        ad[0].emplace(u,v);
    }
    rep(i,q){
        ll u,v;
        in(u,v);
        --u; --v;
        if(u > v) swap(u,v);
        ad[0].erase(pa(u,v));
        ad[q-i].emplace(u,v);
    }

    OnlineBridge ob(n);

    rep(i,q){
        for(auto [u,v]:ad[i]){
            ob.add_edge(u,v);
        }
        ans[i] = ob.cnt;
    }

    reverse(all(ans));
    rep(i,q) o(ans[i]);
}
```

## 計算量

頂点数を n、追加する辺数を m とする。初期化は O(n)、辺追加は m 回合計で O((n+m) log(n+1))、橋の本数の取得は O(1)。追加空間は O(n)。

## コード

```cpp
struct OnlineBridge{
    ll n,cnt = 0,it = 0;
    vi dsu,uf,ufsi,par,lastv;

    OnlineBridge(ll n):n(n){
        dsu.assign(n,0);
        uf.assign(n,0);
        ufsi.assign(n,1);
        par.assign(n,-1);
        lastv.assign(n,0);
        iota(all(dsu),0);
        iota(all(uf),0);
    }

    ll dsuroot(ll v){
        if(v == -1) return -1;
        if(dsu[v] == v) return v;
        return dsu[v] = dsuroot(dsu[v]);
    }
    ll ufroot(ll v){
        v = dsuroot(v);
        if(uf[v] == v) return v;
        return uf[v] = ufroot(uf[v]);
    }

    void make_root(ll v){
        v = dsuroot(v);
        ll root = v;
        ll child = -1;
        while(v != -1){
            ll pe = dsuroot(par[v]);
            par[v] = child;
            uf[v] = root;
            child = v;
            v = pe;
        }
        ufsi[root] = ufsi[child];
    }
    void step(ll &v,vi &pas,ll &lca){
        if(v == -1) return;
        v = dsuroot(v);
        pas.pb(v);
        if(lastv[v] == it){
            lca = v;
            return;
        }
        lastv[v] = it;
        v = par[v];
    }
    void merge_path(ll u,ll v){
        ++it;
        vi path_u,path_v;
        ll lca = -1;
        while(lca == -1){
            step(u,path_u,lca);
            if(lca != -1) break;
            step(v,path_v,lca);
        }
        for(auto nv:path_v){
            dsu[nv] = lca;
            if(nv == lca) break;
            --cnt;
        }
        for(auto nv:path_u){
            dsu[nv] = lca;
            if(nv == lca) break;
            --cnt;
        }
    }
    void add_edge(ll u,ll v){
        u = dsuroot(u);
        v = dsuroot(v);
        if(u == v) return;
        ll ru = ufroot(u),rv = ufroot(v);

        if(ru != rv){
            ++cnt;
            if(ufsi[ru] > ufsi[rv]){
                swap(u,v);
                swap(ru,rv);
            }
            make_root(u);
            par[u] = v;
            uf[u] = v;
            ufsi[rv] += ufsi[ru];
        }else merge_path(u,v);
    }
};
```
