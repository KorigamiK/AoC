#ifdef KORIGAMIK
#include "/home/origami/Dev/projects/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

// clang-format off
template <class T1, class T2> inline istream &operator>>(istream &in, pair<T1, T2> &p) { in >> p.ff >> p.ss; return in; }
template <typename T> inline istream &operator>>(istream &in, vector<T> &v) { for (size_t i = 0; i < v.size(); ++i) { char c; in >> c; v[i] = c - '0'; } return in; }
template <typename... T> inline void inp(T &...xs) { ((cin >> xs), ...); }
inline void inp(double &x) { string t; inp(t); x = stod(t); }
template<typename... T> inline void print(T... args) { ((cout << args << " "), ...); }
// clang-format on

int main(int argc, char *argv[]) {
    string line;
    long long ans = 0;
    while (getline(cin, line, '\n')) {
#if 0
        auto mx = max_element(line.begin(), line.end() - 1);
        int mxi = distance(line.begin(), mx);
        auto mxj = max_element(line.begin() + mxi + 1, line.end());
        int m = (*mx - '0') * 10 + *mxj - '0';
        dbg(*mx, *mxj, m);
        ans += m;
#elif 0
        stringstream ss(line);
        vector<int> d(line.length());
        ss >> d;
        dbg(d.size());
        vector<vector<long long>> memo(d.size() + 1, vector<long long>(13, -1));
        auto f = [&](auto &&self, int i, int len) -> long long {
            if (len == 12)
                return 0;
            if (i >= (int)d.size())
                return LLONG_MIN / 2;
            auto &res = memo[i][len];
            if (res != -1)
                return res;
            long long take = d[i] * (long long)pow(10LL, 11 - len) + self(self, i + 1, len + 1);
            long long skip = self(self, i + 1, len);
            return res = max(take, skip);
        };
        long long best = f(f, 0, 0);
        cout << setw(12) << setfill('0') << best << endl;
        ans += best;
#else
        vector<int> d(line.size());
        for (int i = 0; i < line.size(); ++i)
            d[i] = line[i] - '0';
        long long r = 0;
        for (int s = 0, p = 12; p; --p) {
            auto it = max_element(d.begin() + s, d.end() - p + 1);
            r += *it * (long long)pow(10, p - 1);
            s = it - d.begin() + 1;
        }
        ans += r;
#endif
    }
    cout << ans;
    return 0;
}
