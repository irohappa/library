struct point{
    ll i,j,c,d;
    point(ll i = 0, ll j = 0, ll d = 0, ll c = 0):i(i),j(j),d(d),c(c){}
    point operator +(point u){
        return point(i+u.i,j+u.j,u.d,c+u.c);
    };
};
int meiro_01bfs(ll h,ll w,char S,char T){
    vs s(h);
    rep(i,h) cin >> s[i];
    ll sh,sw,th,tw;
    rep(i,h)rep(j,w){
        if(s[i][j] == S) sh = i,sw = j;
        if(s[i][j] == T) th = i,tw = j;
    }
    auto bfs = [&](){
        ll type = 4;
        vvvi dist(h,vvi(w,vi(type,inf)));
        auto cost = [&](point v){
            if(v.i<0 || v.j<0 || h<=v.i || w<=v.j) return inf;
            if(s[v.i][v.j] == '#') return 1LL;
            return 0LL;
        };
        deque<point> q;
        rep(i,type){
            q.push_back({sh,sw,i,0});
            dist[sh][sw][i] = 0;
        }
        while(!q.empty()){
            point v = q.front();
            q.pop_front();
            if(dist[v.i][v.j][v.d] < v.c) continue;
            rep(a,4){
                point u = v + point(dx[a],dy[a],a,0);
                ll cos = cost(u);
                if(cos >= inf) continue;
                //if(v.d != a) ++cos; //方向転換
                u.c += cos;
                if(dist[u.i][u.j][u.d]<=u.c) continue;
                if(cos == 0) q.push_front(u);
                else q.push_back(u);
                dist[u.i][u.j][u.d] = u.c;
            }
        }
        ll mn = inf;
        rep(i,type) mn = min(mn,dist[th][tw][i]);
        return mn;
    };
    return bfs();
}
