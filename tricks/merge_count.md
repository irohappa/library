# Merge Count

```cpp

    auto merge_cnt = [&](vp &a,vp &b){
        assert(a.size() == b.size());
        ll si = a.size();
        map<ll,ll> k;
        rep(i,si) k[a[i].first] += a[i].second;
        rep(i,si) k[b[i].first] += b[i].second;
        vp c;
        for(auto t:k){
            c.push_back(t);
            if(c.size() == si) break;
        }
        return c;
    };
```
