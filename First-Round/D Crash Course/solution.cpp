#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <cstdio>

using namespace std;

void solve() {
    int N;
    if (!(cin >> N)) return;
    
    string S;
    if (!(cin >> S)) return;

    int first_A = -1;
    for (int i = 0; i < N; ++i) {
        if (S[i] == 'A') {
            first_A = i;
            break;
        }
    }

    int last_B = -1;
    for (int i = N - 1; i >= 0; --i) {
        if (S[i] == 'B') {
            last_B = i;
            break;
        }
    }

    if (first_A == -1) {
        cout << "Bob";
        return;
    }

    if (last_B == -1) {
        cout << "Alice";
        return;
    }

    if (first_A > last_B) {
        cout << "Alice";
        return;
    }

    int a_mix = 0;
    int b_mix = 0;

    for (int i = first_A; i <= last_B; ++i) {
        if (S[i] == 'A') {
            a_mix++;
        } else {
            b_mix++;
        }
    }

    if (a_mix > b_mix) {
        cout << "Alice";
    } else if (b_mix > a_mix) {
        cout << "Bob";
    } else { 
        if (S[first_A] == 'A') {
            cout << "Bob";
        } else {
            cout << "Bob";
        }
    }
}

int main() {
    if (freopen("input.txt", "r", stdin) == NULL) {
        return 1;
    }
    if (freopen("output.txt", "w", stdout) == NULL) {
        return 1;
    }

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (!(cin >> t)) return 0;
    
    for (int i = 1; i <= t; ++i) {
        cout << "Case #" << i << ": ";
        solve();
        cout << "\n";
    }

    return 0;
}