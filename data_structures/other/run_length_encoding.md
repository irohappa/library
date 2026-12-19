# Run Length Encoding

```cpp

vector<pair<char,ll>> Runlength(string s){
  ll ss = s.size(),j=0;
  vector<pair<char,int>> res;
  res.push_back(make_pair(s[0],1));
  for(ll i = 1; i < ss; ++i){
    if(s[i-1]==s[i]){
      ++res[j].second;
    } else {
      res.push_back(make_pair(s[i],1));
      ++j;
    }
  }
  return res;
}
```
