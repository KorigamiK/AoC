#ifdef KORIGAMIK
#include "/Users/ori/Developer/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

int main(int argc, char *argv[]) {
    string line;
    vector<string> lines;
    while (getline(cin, line))
        lines.emplace_back(line);
    int n = lines.size(), m = lines[0].length();
    set<pair<int, int>> ps;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (lines[i][j] == '#') {
                ps.insert({i, j});
            }
        }
    }
    dbg(ps);
    auto ds = vector<pair<int, int>>{{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    int ans = 0;

#if 0
    for (auto [i, j] : ps) {
        for (int l = 1; l < n; ++l) {
            bool ok = true;
            for (auto [di, dj] : ds) {
                int ni = i + di * l, nj = j + dj * l;
                if (ni < 0 || ni >= n || nj < 0 || nj >= m) {
                    ok = false;
                    break;
                }
                if (!ps.contains({ni, nj})) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                ++ans;
                dbg(i, j, l);
            }
        }
    }
#endif
    for (auto [i, j] : ps) {
        for (int l = 1; l < n; ++l) {
            for (int t = 0; t < l; ++t) {
                bool ok = true;
                for (auto [di, dj] : ds) {
                    int a = l - t;
                    int b = t;
                    int ni = i + di * a + dj * b;
                    int nj = j - di * b + dj * a;
                    if (ni < 0 || ni >= n || nj < 0 || nj >= m) {
                        ok = false;
                        break;
                    }
                    if (!ps.contains({ni, nj})) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    ++ans;
                    dbg(i, j, (pair<int, int>{l, t}));
                }
            }
        }
    }

    cout << ans << endl;
    return 0;
}
