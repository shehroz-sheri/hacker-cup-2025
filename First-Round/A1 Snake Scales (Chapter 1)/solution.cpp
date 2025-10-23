#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <fstream>

using namespace std;

void solve_case(int case_num) {
    int N;
    if (!(cin >> N)) return;

    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    if (N <= 1) {
        cout << "Case #" << case_num << ": " << 0 << "\n";
        return;
    }

    int min_ladder_height = 0;

    for (int i = 0; i < N - 1; ++i) {
        int difference = abs(A[i+1] - A[i]);
        min_ladder_height = max(min_ladder_height, difference);
    }

    cout << "Case #" << case_num << ": " << min_ladder_height << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int T;
    if (!(cin >> T)) return 0;

    for (int t = 1; t <= T; ++t) {
        solve_case(t);
    }

    return 0;
}
