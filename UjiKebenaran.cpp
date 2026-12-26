// =====================================================================
//  UjiKebenaran.cpp  -  uji kebenaran, menu 3 (pemilik: Anggota 2)
//  FR-08:
//   (a) contoh manual w = {1,3,4,5}, v = {1,4,5,7}, W = 7 + cetak tabel K
//   (b) 500 kasus acak (seed 42) dibandingkan dengan brute force
//   (c) data churn asli dengan W = 100, 1000, 3000
// =====================================================================
#include "UjiKebenaran.h"
#include "Knapsack.h"

#include <iostream>
#include <iomanip>
#include <random>
#include <vector>
#include <algorithm>

using namespace std;

static void cetakTabel(const vector<int>& w, const vector<int>& v, int W) {
    int n = w.size();
    vector<vector<int>> K(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int c = 0; c <= W; c++) {
            K[i][c] = K[i - 1][c];
            if (w[i - 1] <= c) {
                K[i][c] = max(K[i][c], v[i - 1] + K[i - 1][c - w[i - 1]]);
            }
        }
    }

    cout << "Tabel K(i, c):\n      c:";
    for (int c = 0; c <= W; c++) cout << setw(4) << c;
    cout << "\n";
    for (int i = 0; i <= n; i++) {
        cout << "  i=" << i << "    ";
        for (int c = 0; c <= W; c++) cout << setw(4) << K[i][c];
        cout << "\n";
    }
}


static bool lacakBalikBenar(const vector<int>& w, const vector<int>& v,
                            int W, const KnapsackResult& r) {
    long long totalW = 0, totalV = 0;
    int sebelumnya = -1;
    for (int idx : r.chosen) {
        if (idx < 0 || idx >= (int)w.size() || idx <= sebelumnya) return false;
        sebelumnya = idx;
        totalW += w[idx];
        totalV += v[idx];
    }
    return totalW == r.totalWeight && totalW <= W && totalV == r.bestValue;
}


bool runCorrectnessTests(const vector<Customer>& churnCustomers) {
    bool semuaLulus = true;


    cout << "=== [FR-08a] Contoh manual (jawaban benar = 9) ===\n";
    vector<int> w = {1, 3, 4, 5};
    vector<int> v = {1, 4, 5, 7};
    int W = 7;
    cetakTabel(w, v, W);

    KnapsackResult iter = knapsackIterative(w, v, W);
    KnapsackResult memo = knapsackRecursiveMemo(w, v, W);
    long long bf = knapsackBruteForce(w, v, W);

    cout << "Iteratif = " << iter.bestValue << ", Rekursif = " << memo.bestValue
         << ", Brute force = " << bf << "\n";
    cout << "Item terpilih (1-based):";
    for (int idx : iter.chosen) cout << " " << idx + 1;
    cout << "\n";

    if (iter.bestValue != 9 || memo.bestValue != 9 || bf != 9 ||
        !lacakBalikBenar(w, v, W, iter)) {
        cout << "[GAGAL] Contoh manual tidak sesuai.\n";
        semuaLulus = false;
    }


    cout << "\n=== [FR-08b] 500 uji acak vs brute force (seed 42) ===\n";
    mt19937 rng(42);
    uniform_int_distribution<int> acakN(0, 15);
    uniform_int_distribution<int> acakW(0, 300);
    uniform_int_distribution<int> acakBerat(1, 120);
    uniform_int_distribution<int> acakNilai(1, 9000);

    int lulus = 0;
    for (int t = 0; t < 500; t++) {
        int n = acakN(rng);
        int cap = acakW(rng);
        vector<int> tw(n), tv(n);
        for (int i = 0; i < n; i++) {
            tw[i] = acakBerat(rng);
            tv[i] = acakNilai(rng);
        }

        long long kunci = knapsackBruteForce(tw, tv, cap);
        KnapsackResult r1 = knapsackIterative(tw, tv, cap);
        KnapsackResult r2 = knapsackRecursiveMemo(tw, tv, cap);
        KnapsackResult r3 = knapsackRecursiveNaive(tw, tv, cap);

        bool ok = r1.bestValue == kunci && r2.bestValue == kunci && r3.bestValue == kunci &&
                  lacakBalikBenar(tw, tv, cap, r1) && lacakBalikBenar(tw, tv, cap, r2);
        if (ok) lulus++;
        else semuaLulus = false;
    }
    cout << "Iteratif, rekursif memo, dan tanpa memo: " << lulus << " / 500 lulus\n";


    cout << "\n=== [FR-08c] Data churn asli (n = " << churnCustomers.size() << ") ===\n";
    vector<int> dw, dv;
    for (const Customer& c : churnCustomers) {
        dw.push_back(c.weight);
        dv.push_back(c.value);
    }

    int anggaran[] = {100, 1000, 3000};
    for (int B : anggaran) {
        KnapsackResult a = knapsackIterative(dw, dv, B);
        KnapsackResult b = knapsackRecursiveMemo(dw, dv, B, false);
        bool sama = a.bestValue == b.bestValue && lacakBalikBenar(dw, dv, B, a);
        cout << "  W = " << setw(4) << B
             << " | iteratif " << a.bestValue << " | rekursif " << b.bestValue
             << " | " << a.chosen.size() << " pelanggan, biaya " << a.totalWeight
             << " | subproblem " << a.statesVisited << " / " << b.statesVisited
             << (sama ? "  [SAMA]" : "  [BEDA!]") << "\n";
        if (!sama) semuaLulus = false;
    }

    return semuaLulus;
}
