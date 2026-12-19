# Euclidean Algorithm

```cpp
using i128 = __int128_t;

// in : a>0 & b>0 g = gcd(a, b) >= 0
// out: (x,y)  ax + by = g.
ll extGCD(ll a, ll b, ll &x, ll &y){
    if(b == 0){
        x = (a < 0 ? -1 : 1);
        y = 0;
        return abs(a);
    }

    ll p, q;
    ll g = extGCD(b, a%b, p, q);
    x = q;
    y = p - (a/b) * q;
    return g;
}

// find (x,y) ax + by = c.
// false 解なし
bool solve_equation(ll a, ll b, ll c, ll &x, ll &y){
    if(a == 0 && b == 0){
        x = y = 0;
        return c == 0;
    }

    ll g = extGCD(a, b, x, y);
    if(c % g != 0) return false;

    x = (i128)x * (c / g);
    y = (i128)y * (c / g);
    return true;
}

```
