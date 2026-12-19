# Merge

```cpp
auto merge = [&](vi &a,vi &b){
        assert(a.size() == b.size());
        vi c = a;
        rep(i,b.size()) c.emplace_back(b[i]);
        sort(all(c));
        //reverse(all(c));
        rep(i,b.size()) c.pop_back();
        return c;
    };
```
