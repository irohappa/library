# Zero One BFS

```cpp
//幾何のpoint用いて
auto dij = [&](ll sx,ll sy){
        list<point> q;
        q.push_back({sx,sy,0});
        vs s(h);
        while(!q.empty()){
            point v = q.front();
            q.pop_front();
            if(v.c>=dist[v.i][v.j]) continue;
            dist[v.i][v.j] = v.c;
            rep(a,4){
                point u = v;
                u = u + point(dx[a],dy[a],0);
                if(u.i<0 || u.j<0 || h<=u.i || w<=u.j) continue;
                if(u.c>=dist[u.i][u.j]) continue;
                if(s[u.i][u.j] == '#') continue;
                if(cost() == 0)q.push_front(u);
                else{
                    ++u.c;
                    q.push_back(u);
                }
            }
        }
    };
```
