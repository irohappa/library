# Grid

```cpp
auto bfs = [&](ll sx,ll sy){
        auto skip = [&](point v){
            if(s[v.i][v.j] == '#') return true;
            return false;
        };
        queue<point> q;
        q.push({sx,sy,0});
        while(!q.empty()){
            point v = q.front();
            q.pop();
            if(v.c>=dist[v.i][v.j]) continue;
            dist[v.i][v.j] = v.c;
            ++v.c;
            rep(a,4){
                point u = v;
                u = u + point(dx[a],dy[a],0);
                if(u.i<0 || u.j<0 || h<=u.i || w<=u.j) continue;
                if(skip(u)) continue;
                if(u.c>=dist[u.i][u.j]) continue;
                q.push(u);
            }
        }
    };
```
