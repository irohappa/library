# Mod

```cpp
void chmod(ll &x,ll y){
	y %= mod;
	x = (x+y+mod)%mod;
	return;
}
```
