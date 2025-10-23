#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <queue>
#include <fstream>

using namespace std;

bool check(int N, const vector<int>& A, int h_test) {
    if (N == 0) return true;

    vector<bool> visited(N, false);
    queue<int> q;
    int visited_count = 0;

    for (int i = 0; i < N; ++i) {
        if (A[i] <= h_test) {
            visited[i] = true;
            q.push(i);
            visited_count++;
        }
    }

    if (visited_count == 0 && N > 0) {
        return false;
    }
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        int neighbors[] = {u - 1, u + 1};
        
        for (int i = 0; i < 2; ++i) { 
            int v = neighbors[i];
            
            if (v >= 0 && v < N) {
                if (!visited[v] && abs(A[u] - A[v]) <= h_test) {
                    visited[v] = true;
                    q.push(v);
                    visited_count++;
                }
            }
        }
    }

    return visited_count == N;
}

void solve_case(int case_num, istream& cin, ostream& cout) {
    int N;
    if (!(cin >> N)) return;

    vector<int> A(N);
    int max_A = 0;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        max_A = max(max_A, A[i]);
    }

    if (N == 0) {
        cout << "Case #" << case_num << ": " << 0 << "\n";
        return;
    }

    int L = 0;
    int R = max_A; 
    int min_h = max_A;

    while (L <= R) {
        int mid = L + (R - L) / 2; 

        if (check(N, A, mid)) {
            min_h = mid;
            R = mid - 1;
        } else {
            L = mid + 1;
        }
    }

    cout << "Case #" << case_num << ": " << min_h << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ifstream fin("input.txt");
    ofstream fout("output.txt");

    int T;
    if (!(fin >> T)) return 0;

    for (int t = 1; t <= T; ++t) {
        solve_case(t, fin, fout);
    }

    fin.close();
    fout.close();

    return 0;
}
