#ifdef KORIGAMIK
#include "/home/origami/Dev/projects/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

int main(int argc, char *argv[]) {
    string line;
    vector<string> g;
    while (getline(cin, line) && !line.empty())
        g.emplace_back(line);
    if (g.empty())
        return 0;

    int m = g.size(), n = g[0].length();
    int ans = 0;
    // dx, dy pairs for 8 directions: N, NE, E, SE, S, SW, W, NW
    // Formatted as {row_diff, col_diff}
    int d[] = {-1, 0, -1, 1, 0, 1, 1, 1, 1, 0, 1, -1, 0, -1, -1, -1};

    auto check = [&](int i, int j) {
        if (g[i][j] != '@')
            return false;
        int f = 0;
        for (int dd = 0; dd < 16; dd += 2) {
            int dy = d[dd], dx = d[dd + 1];
            int y = i + dy, x = j + dx;
            if (y < 0 or y >= m or x < 0 or x >= n)
                continue;
            if (g[y][x] == '@')
                ++f;
        }
        return f < 4;
    };

    queue<pair<int, int>> q;
    vector in_q(m, vector<bool>(n, false));

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (g[i][j] == '@') {
                q.emplace(i, j);
                in_q[i][j] = true;
            }
        }
    }

    while (!q.empty()) {
        auto [curr_y, curr_x] = q.front();
        q.pop();
        in_q[curr_y][curr_x] = false;
        if (g[curr_y][curr_x] != '@') continue;
        if (check(curr_y, curr_x)) {
            g[curr_y][curr_x] = '.';
            ans++;
            for (int dd = 0; dd < 16; dd += 2) {
                int y = curr_y + d[dd], x = curr_x + d[dd + 1];
                if (y >= 0 and y < m and x >= 0 and x < n and g[y][x] == '@' and !in_q[y][x]) {
                    q.emplace(y, x);
                    in_q[y][x] = true;
                }
            }
        }
    }

    cout << ans << endl;
    return 0;
}
