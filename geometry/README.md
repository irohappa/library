# Geometry

```cpp
struct point{
    ll i,j,c;
    point(ll i = 0, ll j = 0,ll c = 0):i(i),j(j),c(c){}
    point operator +(point u){
        return point(i+u.i,j+u.j,c+u.c);
    };
};
```

- [Convex Hull](convex_hull.md)
- [Test](test.md)
