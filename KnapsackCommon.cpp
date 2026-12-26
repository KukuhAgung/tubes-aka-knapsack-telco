#include "Knapsack.h"
#include <vector>

using namespace std;

long long knapsackBruteForce(const vector<int>& w, const vector<int>& v, int W) {
    int n = w.size();
    long long terbaik = 0;
    for (long long mask = 0; mask < (1LL << n); mask++) {
        long long totalW = 0, totalV = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1LL << i)) {
                totalW += w[i];
                totalV += v[i];
            }
        }
        if (totalW <= W && totalV > terbaik) terbaik = totalV;
    }
    return terbaik;
}


double estimateTableBytes(int n, int W) {
    return (double)(n + 1) * (double)(W + 1) * sizeof(int);
}
