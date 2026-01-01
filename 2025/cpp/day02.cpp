#ifdef KORIGAMIK
#include "/home/origami/Dev/projects/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

int main(int argc, char *argv[]) {
  string line;
  long long ans = 0;
  while (getline(cin, line, ',')) {
    long long fst, lst;
    sscanf(line.c_str(), "%lld-%lld", &fst, &lst);
    dbg(fst, lst);
    for (long long x = fst; x <= lst; ++x) {
      string s = to_string(x);
      for (int l = 1; l <= (int)s.size() / 2; ++l) {
        if (s.size() % l != 0) continue;
        string s1 = s.substr(0, l);
        bool f = true;
        for (int i = l; i < s.size(); i += l) {
          if (s.substr(i, l) != s1) {
            f = false;
            break;
          }
        }
        if (f) {
          dbg(x);
          ans += x;
          break;
        }
      }
    }
  }
  cout << ans << "\n";
  return 0;
}
