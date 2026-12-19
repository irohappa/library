# Polar Angle Sort

## 使い方

GNU C++17 で `#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;` を使う。 原点を先頭に置き、正の x 軸から反時計回りに並べる。同じ向きの点の順序は決まらない。

```cpp
vector<Vec> p = {{0,1},{1,0},{-1,0}};
sort(p.begin(),p.end());
```

座標は `double` だが、内積・外積・長さの二乗と除数は `ll`。小数の切り捨てに注意。特に `normalize()` は長さが 1 未満だと除数が 0 になる。

[参考動画](https://www.youtube.com/watch?v=UWbGRhF3Ozw&t=9564s)

## コード

```cpp
//https://www.youtube.com/watch?v=UWbGRhF3Ozw&t=9564s
struct Vec{
    double x,y;
    Vec(double x = 0, double y = 0): x(x), y(y) {}
    Vec& operator+=(const Vec& v){x += v.x; y += v.y;return *this;}
    Vec operator+(const Vec& v)const{return Vec(*this) += v;}
    Vec& operator-=(const Vec& v){x -= v.x; y -= v.y;return *this;}
    Vec operator-(const Vec& v)const{return Vec(*this) -= v;}
    Vec& operator*=(ll s){x *= s; y*= s; return *this;}
    Vec operator*(ll s)const{return Vec(*this) *= s;}
    Vec& operator/=(ll s){x /= s; y /= s; return *this;}
    Vec operator/(ll s)const{return Vec(*this) /= s;}
    ll dot(const Vec& v) const{ return x*v.x + y*v.y;}
    ll cross(const Vec& v) const{ return x*v.y - v.x*y;}
    ll norm2() const{ return x*x + y*y;}
    double norm() const{ return sqrt(norm2());}
    Vec normalize() const{ return *this/norm();}
    Vec rotate90() const{ return Vec(y, -x);}
    int ort() const{ // orthant
        if(x == 0 && y == 0) return 0;
        if(y>0 || (y == 0 && x>0)) return 1;
        return 2;
    }
    bool operator<(const Vec& v) const{
        int o = ort(), vo = v.ort();
        if (o != vo) return o < vo;
        return cross(v) > 0;
    }
};
istream& operator>>(istream& is, Vec& v){
    is >> v.x >> v.y; return is;
}
ostream& operator<<(ostream& os,const Vec& v){
    os << v.x <<" "<< v.y; return os;
}
```
