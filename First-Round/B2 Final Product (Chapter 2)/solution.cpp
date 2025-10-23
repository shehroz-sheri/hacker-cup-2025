#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>

using namespace std;

const long long MOD = 1e9 + 7;

long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, MOD - 2);
}

vector<long long> fact;
vector<long long> invFact;

void precompute(int max_e) {
    fact.resize(max_e + 1);
    invFact.resize(max_e + 1);

    fact[0] = 1;
    for (int i = 1; i <= max_e; ++i) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    invFact[max_e] = modInverse(fact[max_e]);
    for (int i = max_e - 1; i >= 0; --i) {
        invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
    }
}

long long modular_nCr_large_N(long long N, int e) {
    if (e == 0) return 1;

    long long numerator = 1;
    long long N_mod = N % MOD;

    long long start_term = (N_mod + e - 1) % MOD;
    if (start_term < 0) start_term += MOD;

    for (int i = 0; i < e; ++i) {
        long long current_term = (start_term - i);
        if (current_term < 0) current_term += MOD;
        
        numerator = (numerator * current_term) % MOD;
    }

    long long result = (numerator * invFact[e]) % MOD;
    return result;
}

long long calculate_ways(long long N, const map<long long, int>& prime_factors) {
    long long ways = 1;
    for (const auto& pair : prime_factors) {
        int e = pair.second;
        ways = (ways * modular_nCr_large_N(N, e)) % MOD;
    }
    return ways;
}

long long N_global, A_global, B_global;
map<long long, int> B_factors;
long long total_sequences;

void find_divisors_and_count(long long current_X, int prime_idx) {
    if (prime_idx == B_factors.size()) {
        if (current_X <= A_global) {
            long long X = current_X;
            long long Y = B_global / X;

            map<long long, int> X_factors;
            long long temp_X = X;
            for (const auto& pair : B_factors) {
                long long p = pair.first;
                int e_p = 0;
                while (temp_X > 0 && temp_X % p == 0) {
                    temp_X /= p;
                    e_p++;
                }
                if (e_p > 0) {
                    X_factors[p] = e_p;
                }
            }
            
            map<long long, int> Y_factors;
            long long temp_Y = Y;
            for (const auto& pair : B_factors) {
                long long p = pair.first;
                int e_p = 0;
                while (temp_Y > 0 && temp_Y % p == 0) {
                    temp_Y /= p;
                    e_p++;
                }
                if (e_p > 0) {
                    Y_factors[p] = e_p;
                }
            }

            long long ways_X = calculate_ways(N_global, X_factors);
            long long ways_Y = calculate_ways(N_global, Y_factors);

            long long term = (ways_X * ways_Y) % MOD;
            total_sequences = (total_sequences + term) % MOD;
        }
        return;
    }

    vector<pair<long long, int>> factors_vec(B_factors.begin(), B_factors.end());
    long long p = factors_vec[prime_idx].first;
    int e = factors_vec[prime_idx].second;

    long long p_pow = 1;
    for (int a = 0; a <= e; ++a) {
        if (current_X > A_global / p_pow) {
            break;
        }
        long long next_X = current_X * p_pow;
        
        find_divisors_and_count(next_X, prime_idx + 1);

        if (a < e) {
            p_pow *= p; 
        }
    }
}


map<long long, int> factorize(long long b) {
    map<long long, int> factors;
    long long temp = b;

    if (temp % 2 == 0) {
        int count = 0;
        while (temp % 2 == 0) {
            count++;
            temp /= 2;
        }
        factors[2] = count;
    }

    for (long long i = 3; i * i <= temp; i += 2) {
        if (temp % i == 0) {
            int count = 0;
            while (temp % i == 0) {
                count++;
                temp /= i;
            }
            factors[i] = count;
        }
    }

    if (temp > 1) {
        factors[temp] = 1;
    }

    return factors;
}

void solve() {
    B_factors.clear();
    total_sequences = 0;
    
    cin >> N_global >> A_global >> B_global;

    if (B_global == 0) {
        if (B_global < 1) {
             cout << 0 << endl;
             return;
        }
    }

    B_factors = factorize(B_global);

    int max_e = 0;
    for (const auto& pair : B_factors) {
        max_e = max(max_e, pair.second);
    }
    precompute(max_e); 

    find_divisors_and_count(1, 0);

    cout << total_sequences;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    for (int i = 1; i <= t; ++i) {
        cout << "Case #" << i << ": ";
        solve();
        cout << "\n";
    }

    return 0;
}