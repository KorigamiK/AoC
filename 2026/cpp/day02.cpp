#ifdef KORIGAMIK
#include "/Users/ori/Developer/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

int main(int argc, char *argv[]) {
#define int long long
  string s;
  getline(cin, s);
  dbg(s);
  const string pattern = "roygbv";
  int mp[256] = {};
  for (int i = 0; i < (int)pattern.size(); ++i)
    mp[(unsigned char)pattern[i]] = i;
  map<char, int> f;
  for (auto c : s)
    f[c]++;

  auto dist = [&](string &s) -> int {
    int ans = 0, idx = 0;
    for (auto c : s) {
      if (idx < mp[c]) {
        ans += mp[c] - idx;
        idx = mp[c];
      } else {
        ans += 6 - idx + mp[c];
        idx = mp[c];
      }
      // dbg(ans, pattern[idx]);
    }
    return ans;
  };

#if 1
  // calculate the max distance for one of each
  string t = "roygbv";
  int mx = 0;
  do {
    // dbg(t, mx);
    mx = max(mx, dist(t));
  } while (next_permutation(t.begin(), t.end()));
  dbg(mx);
#endif
  string best_s; best_s.reserve(s.size());
  string optimal_order = "rvbgyo";
  for (auto c: optimal_order) {
    best_s += string(f[c], c);
  }
  int ans = dist(best_s);
  dbg(ans);
  cout << ans << endl;
  return 0;
}
