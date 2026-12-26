#include "Knapsack.h"
#include <vector>
#include <algorithm>

using namespace std;


void reconstructFromTable(const vector<int>& table, int n, int W,
                          const vector<int>& w, KnapsackResult& res) {
    res.chosen.clear();
    res.totalWeight = 0;
    if (n <= 0 || W <= 0 || table.empty()) return;

    int lebar = W + 1;
    int c = W;
    for (int i = n; i >= 1; i--) {
        if (table[i * lebar + c] != table[(i - 1) * lebar + c]) {
            res.chosen.push_back(i - 1);
            res.totalWeight += w[i - 1];
            c -= w[i - 1];
        }
    }
    reverse(res.chosen.begin(), res.chosen.end());
}

KnapsackResult knapsackIterative(const vector<int>& w, const vector<int>& v,
                                 int W, bool reconstruct) {
    KnapsackResult res;
    int n = w.size();
    if (n == 0 || W < 0) {
        return res;
    }

    int lebar = W + 1;
    vector<int> K((n + 1) * lebar, 0);

    for (int i = 1; i <= n; i++) {
        for (int c = 0; c <= W; c++) {
            int tidakAmbil = K[(i - 1) * lebar + c];
            int hasil = tidakAmbil;
            if (w[i - 1] <= c) {
                int ambil = v[i - 1] + K[(i - 1) * lebar + (c - w[i - 1])];
                hasil = max(tidakAmbil, ambil);
            }
            K[i * lebar + c] = hasil;
        }
    }

    res.bestValue = K[n * lebar + W];
    res.statesVisited = (long long)n * lebar;

    if (reconstruct) {
        reconstructFromTable(K, n, W, w, res);
    }
    return res;
}
