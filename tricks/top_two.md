# Top Two

```cpp
struct top2 {
    ll v1, i1;
    ll v2, i2;
    //infの値と大小をチェック
    top2 () : v1(-inf), i1(-1), v2(-inf), i2(-1) {}
    void upd(ll v, ll i){
        if (v > v1){
            if(i != i1){
                v2 = v1;
                i2 = i1;
            }
            v1 = v;
            i1 = i;
        }
        else if (v > v2 && i != i1){
            v2 = v;
            i2 = i;
        }
    }
    ll get(ll except){
        return (i1 == except ? v2 : v1);
    }
};

```
