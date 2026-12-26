#ifndef KNAPSACK_H
#define KNAPSACK_H

// =====================================================================
//  Knapsack.h  -  HEADER BERSAMA (isi dikunci, lihat FSD bagian 4.3-4.4)
//  Jangan diubah tanpa persetujuan kedua anggota.
//
//  Relasi rekurensi yang dipakai semua versi:
//    K(0, c) = 0
//    K(i, c) = K(i-1, c)                                     jika w[i-1] > c
//    K(i, c) = max( K(i-1, c), v[i-1] + K(i-1, c - w[i-1]) ) jika w[i-1] <= c
//
//  Tabel DP: std::vector<int> satu dimensi berukuran (n+1)*(W+1),
//  sel K(i, c) berada di indeks i*(W+1) + c.
// =====================================================================

#include <vector>

struct KnapsackResult {
    long long bestValue = 0;      // nilai optimal K(n, W)
    long long totalWeight = 0;    // total weight item terpilih
    std::vector<int> chosen;      // indeks item terpilih (0-based, urut naik)
    long long statesVisited = 0;  // subproblem yang dihitung
};

// --- Anggota 2: KnapsackIteratif.cpp ---
KnapsackResult knapsackIterative(const std::vector<int>& w, const std::vector<int>& v,
                                 int W, bool reconstruct = true);

// Lacak balik dari tabel datar berukuran (n+1) x (W+1), indeks [i*(W+1) + c].
// Dipakai oleh kedua versi. Mengisi res.chosen dan res.totalWeight.
void reconstructFromTable(const std::vector<int>& table, int n, int W,
                          const std::vector<int>& w, KnapsackResult& res);

// --- Anggota 1: KnapsackRekursif.cpp ---
KnapsackResult knapsackRecursiveMemo(const std::vector<int>& w, const std::vector<int>& v,
                                     int W, bool reconstruct = true);
KnapsackResult knapsackRecursiveNaive(const std::vector<int>& w, const std::vector<int>& v,
                                      int W);

// --- Bersama: KnapsackCommon.cpp ---
long long knapsackBruteForce(const std::vector<int>& w, const std::vector<int>& v, int W);
double estimateTableBytes(int n, int W);   // (n+1)*(W+1)*sizeof(int)

#endif
