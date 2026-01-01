#ifdef KORIGAMIK
#include "/home/origami/Dev/projects/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

int main(int argc, char *argv[]) {
  // dial goes from 0 to 99
  // starts at 50
  // ans is the number of times dial is at 0
  int dial = 50;
  int ans = 0;
  string line;
  dbg(-12 % 100);
  while (getline(cin, line)) {
    char c = line[0];
    int move = (c == 'R' ? 1 : -1) * stoi(line.substr(1));
    int left_moves = move % 100;
    int full_moves = abs(move / 100);
    ans += full_moves;
    dbg(move, full_moves, left_moves);
    if (dial != 0 and (dial + left_moves <= 0 or dial + left_moves >= 100)) {
      ans++;
    }
    dial = (dial + left_moves + 100) % 100;
    dbg(dial, ans);
  }
  cout << ans << "\n";
  return 0;
}
