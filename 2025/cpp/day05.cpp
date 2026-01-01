#ifdef KORIGAMIK
#include "/home/origami/Dev/projects/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

using ll = long long;

int main(int argc, char *argv[]) {
    string line;
    vector<pair<ll, ll>> rs;
    vector<ll> ids;

    while (getline(cin, line) && !line.empty()) {
        size_t dash = line.find('-');
        auto s = stoll(line.substr(0, dash));
        auto e = stoll(line.substr(dash + 1));
        rs.emplace_back(s, e);
    }

    while (getline(cin, line)) {
        ids.push_back(stoll(line));
    }

    ranges::sort(rs, [](auto &a, auto &b) -> bool {
        return a.first < b.first;
    });

    vector<pair<ll, ll>> non_overlap;
    for (int i = 0; i < rs.size(); ++i) {
        if (non_overlap.empty() or rs[i].first > non_overlap.back().second) {
            non_overlap.push_back(rs[i]);
        } else {
            non_overlap.back().second = max(non_overlap.back().second, rs[i].second);
        }
    }
    rs = std::move(non_overlap);
    dbg(rs, ids);
    ll ans = 0;
    for (auto r: rs) {
        dbg(r.second - r.first + 1);
        ans += r.second - r.first + 1;
    }
#if 0
    for (auto id : ids) {
        bool allowed = false;
        for (auto &r : rs) {
            if (id >= r.first and id <= r.second) {
                allowed = true;
                break;
            }
        }
        dbg(id, allowed);
        ans += allowed;
    }
#endif
    cout << ans;
    return 0;
}
