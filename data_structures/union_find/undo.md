# Undo

```cpp
struct undo_Union_Find{

    vi par;
    stack<pair<int,int>> history;
    undo_Union_Find(int n) : par(n,-1){}
    
    int root(int x){
        if(par[x] < 0) return x;
        return root(par[x]);
    }
    bool issame(int x,int y){
        return root(x) == root(y);
    }
    bool unite(int x,int y){
        x = root(x),y = root(y);
        history.emplace(x,par[x]);
        history.emplace(y,par[y]);
        if(x == y) return false;
        if(par[x] > par[y]) swap(x,y);
        par[x] += par[y];
        par[y] = x;
        return true;
    }
    ll size(int x){
      return -par[root(x)];
    }
    //1-setp undo
    void undo(){
        rep(iter,2){
            par[history.top().first] = history.top().second;
            history.pop();
        }
    }
    // erase history
    void snapshot(){
        while(!history.empty()) history.pop();
    }

    void rollback(){
        while(!history.empty()) undo();
    }
};
```
