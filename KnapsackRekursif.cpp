// =====================================================================
//  KnapsackRekursif.cpp  -  versi rekursif (pemilik: Anggota 1)
//  FR-05 rekursif dengan memo (top-down) dan FR-06 rekursif tanpa memo.
//
//  Relasi rekurensi (sama dengan versi iteratif):
//    K(0, c) = 0
//    K(i, c) = K(i-1, c)                                     jika w[i-1] > c
//    K(i, c) = max( K(i-1, c), v[i-1] + K(i-1, c - w[i-1]) ) jika w[i-1] <= c
// =====================================================================
#include "Knapsack.h"
#include <vector>
#include <algorithm>

using namespace std;

static vector<int> berat;
static vector<int> nilai;
static vector<int> memo;
static int lebar;
static long long hitung;

int solveMemo(int i, int c) {
    int idx = i * lebar + c;
    if (memo[idx] != -1) {
        return memo[idx];
    }
    hitung++;

    int tidakAmbil = solveMemo(i - 1, c);
    int hasil = tidakAmbil;
    if (berat[i - 1] <= c) {
        int ambil = nilai[i - 1] + solveMemo(i - 1, c - berat[i - 1]);
        hasil = max(tidakAmbil, ambil);
    }

    memo[idx] = hasil;
    return hasil;
}

KnapsackResult knapsackRecursiveMemo(const vector<int>& w, const vector<int>& v,
                                     int W, bool reconstruct) {
    KnapsackResult res;
    int n = w.size();
    if (n == 0 || W < 0) {
        return res;
    }

    berat = w;
    nilai = v;
    lebar = W + 1;
    hitung = 0;

    memo.assign((n + 1) * lebar, -1);
    for (int c = 0; c <= W; c++) {
        memo[c] = 0;
    }

    res.bestValue = solveMemo(n, W);
    res.statesVisited = hitung;

    if (reconstruct) {
        reconstructFromTable(memo, n, W, w, res);
    }
    return res;
}

long long solveNaive(int i, int c) {
    hitung++;
    if (i == 0) {
        return 0;
    }

    long long tidakAmbil = solveNaive(i - 1, c);
    long long hasil = tidakAmbil;
    if (berat[i - 1] <= c) {
        long long ambil = nilai[i - 1] + solveNaive(i - 1, c - berat[i - 1]);
        hasil = max(tidakAmbil, ambil);
    }
    return hasil;
}

KnapsackResult knapsackRecursiveNaive(const vector<int>& w, const vector<int>& v, int W) {
    KnapsackResult res;
    int n = w.size();
    if (n == 0 || W < 0) {
        return res;
    }

    berat = w;
    nilai = v;
    hitung = 0;

    res.bestValue = solveNaive(n, W);
    res.statesVisited = hitung;
    return res;
}
