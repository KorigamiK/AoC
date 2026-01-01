#ifdef KORIGAMIK
#include "/home/origami/Dev/projects/dotfiles/snippets/debug.hpp"
#undef ff
#else // !KORIGAMIK
#define dbg(...) ((void)0)
#endif

int main() {
    vector<string> grid;
    string line;
    size_t width = 0;
    while (getline(cin, line)) {
        grid.push_back(line);
        width = max(width, line.size());
    }
    for (auto &s : grid)
        s.resize(width, ' ');

    string op_row = grid.back();
    grid.pop_back();

    vector<long long> col_values(width);

    for (int c = 0; c < width; ++c) {
        long long val = 0;
        bool has_digits = false;
        bool is_sep = (op_row[c] == ' '); // Sep requires op_row to be space too

        for (const auto &row : grid) {
            if (row[c] != ' ') {
                is_sep = false; // Found non-space, so not a separator
                if (isdigit(row[c])) {
                    val = val * 10 + (row[c] - '0');
                    has_digits = true;
                }
            }
        }
        // If it was purely spaces, mark as -1. Otherwise store the number.
        col_values[c] = is_sep ? -1 : val;
    }

    // --- STEP 3: SOLVE (Simple 1D Loop) ---
    // Now we just scan our 1D array Right-to-Left.
    long long grand_total = 0;

    vector<long long> current_block;
    char current_op = '+';

    // Helper to process the accumulated block
    auto flush = [&]() {
        if (current_block.empty())
            return;
        long long res = current_block[0];
        for (size_t i = 1; i < current_block.size(); ++i) {
            if (current_op == '+')
                res += current_block[i];
            else
                res *= current_block[i];
        }
        grand_total += res;
        current_block.clear();
        current_op = '+'; // Reset op
    };

    for (int c = width - 1; c >= 0; --c) {
        if (col_values[c] == -1) {
            flush(); // Hit separator -> Calculate & Reset
        } else {
            current_block.push_back(col_values[c]);
            // Check if this column had the operator
            if (op_row[c] != ' ')
                current_op = op_row[c];
        }
    }
    flush(); // Final flush for the leftmost block

    cout << grand_total << endl;
    return 0;
}
