#include <iostream>
#include <vector>
#include <map>
#include <cstdio>

void solve(int case_num) {
    int n;
    std::cin >> n;
    std::map<int, long long> counts;
    counts[0] = 1;
    int current_px = 0;
    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;
        current_px ^= a;
        counts[current_px]++;
    }

    long long n_ll = n;
    long long total_len_sum = n_ll * (n_ll + 1) * (n_ll + 2) / 6;

    long long deduction = 0;
    for (auto const& element : counts) {
        long long count = element.second;
        if (count >= 2) {
            deduction += count * (count - 1) * (count + 1) / 6;
        }
    }

    long long total_cost = total_len_sum - deduction;
    std::cout << "Case #" << case_num << ": " << total_cost << "\n";
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    for (int i = 1; i <= t; ++i) {
        solve(i);
    }

    return 0;
}