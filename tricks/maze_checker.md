# Maze Checker

```cpp
function<bool(ll,ll)> mc = [&](ll nh,ll nw){
    if(nh<0 || nw<0 || h<=nh || w<=nw) return true;
    else return false;
	};
```
