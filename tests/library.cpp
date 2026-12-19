#include "../string/trie.hpp"
#include "../string/rolling_hash.hpp"
#include "../data_structure/sparse_table.hpp"
#include <random>
#include <string>

int main() {
    Trie<> t;
    assert(!t.search("") && !t.start_with("a"));
    t.insert("abc");
    t.insert("abc", 7);
    t.insert("abd");
    t.insert("");
    assert(t.count() == 4 && t.size() == 5 && t.search(""));
    assert(t.start_with("ab") && t.count_prefix("ab") == 3);
    assert(!t.search("ab") && t.search("abc") && !t.search("A"));
    Trie<2,0> bits;
    bits.insert_val(5, 2);
    assert(bits.search(std::string_view("\1\0\1", 3)));

    RollingHash rh(std::string(10000, 'x'));
    assert(rh.get_hash(0,9999) == rh.get_hash(1,10000));
    assert(rh.get_hash(0,1) != rh.get_hash(0,2));
    std::mt19937 gen(42);
    for (int n = 0; n <= 70; ++n) {
        std::vector<int> a(n);
        std::vector<std::string> words;
        std::string s;
        for (int& x : a) {
            x = int(gen()%101)-50;
            s += char(gen()%256);
            words.emplace_back(1, s.back());
        }
        rh.init(s);
        sparse_table<int> sum(a,0);
        sparse_table<std::string> concat(words,"");
        auto mn = [](int x, int y) { return std::min(x,y); };
        sparse_table<int,decltype(mn)> rmq(a,100,mn);
        for (int l = 0; l <= n; ++l) {
            int total = 0, best = 100;
            for (int r = l; r <= n; ++r) {
                auto sub = s.substr(l,r-l);
                assert(sum.c(l,r) == total && rmq.c(l,r) == best);
                assert(concat.c(l,r) == sub);
                assert(rh.get_hash(l,r) == RollingHash(sub).get_hash(0,r-l));
                if (r < n) total += a[r], best = mn(best,a[r]);
            }
        }
    }
}
