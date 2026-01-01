#ifdef KORIGAMIK
#include "/home/origami/Dev/projects/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

int main(int argc, char *argv[]) {
    vector<string> g;
    string line;
    while (getline(cin, line)) g.emplace_back(line);
    dbg(g);
    int src;
    for (src = 0; g[0][src] != 'S'; ++src);
    dbg(src);
    for (int i = 1; i < (int)g.size(); ++i) {
        
    }
    return 0;
}
