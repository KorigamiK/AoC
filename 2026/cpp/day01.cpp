#ifdef KORIGAMIK
#include "/Users/ori/Developer/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif


int main(int argc, char *argv[]) {
    map<int, int> f;
    int n;
    while (cin >> n) f[n]++;
    dbg(f);
    set<pair<int, int>> s;
    for (auto [k, v] : f) s.insert({v, k});
    int i = 3;
    long long ans = 1;
    for (auto it = s.begin(); it != s.end() and i > 0; it++, i--) {
        ans *= it->second;
    }
    cout << (ans);
    return 0;
}
