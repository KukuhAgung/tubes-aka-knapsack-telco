#include "Benchmark.h"
#include "Knapsack.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;

const int ITERATIF = 1;
const int REKURSIF = 2;
const int NAIF     = 3;

struct Baris {
    string skenario;
    int n;
    int W;
    string algoritma;
    double rataMs;
    int ulangan;
    long long state;
    long long nilai;
};

static vector<Baris> hasil;

string namaAlgoritma(int alg) {
    if (alg == ITERATIF) return "iteratif";
    if (alg == REKURSIF) return "rekursif";
    return "naif";
}

KnapsackResult jalankan(int alg, const vector<int>& w, const vector<int>& v, int W) {
    if (alg == ITERATIF) return knapsackIterative(w, v, W, false);
    if (alg == REKURSIF) return knapsackRecursiveMemo(w, v, W, false);
    return knapsackRecursiveNaive(w, v, W);
}

Baris ukur(const string& skenario, int alg, const vector<int>& w, const vector<int>& v, int W) {
    KnapsackResult r = jalankan(alg, w, v, W);

    double totalMs = 0;
    int ulangan = 0;
    while (ulangan < 100000 && (ulangan < 3 || totalMs < 200)) {
        auto mulai = chrono::steady_clock::now();
        jalankan(alg, w, v, W);
        auto selesai = chrono::steady_clock::now();
        double ms = chrono::duration<double, milli>(selesai - mulai).count();
        totalMs += ms;
        ulangan++;
        if (alg == NAIF && ms > 10000) break;
    }

    Baris b;
    b.skenario = skenario;
    b.n = w.size();
    b.W = W;
    b.algoritma = namaAlgoritma(alg);
    b.rataMs = totalMs / ulangan;
    b.ulangan = ulangan;
    b.state = r.statesVisited;
    b.nilai = r.bestValue;
    return b;
}

void cetak(const Baris& b) {
    cout << "  " << left << setw(13) << b.skenario
         << " n=" << setw(5) << b.n
         << " W=" << setw(5) << b.W
         << " " << setw(9) << b.algoritma
         << right << fixed << setprecision(4) << setw(12) << b.rataMs << " ms"
         << "  state=" << b.state
         << "  nilai=" << b.nilai << "\n";
}

void ambilData(const vector<Customer>& data, int n, vector<int>& w, vector<int>& v) {
    w.clear();
    v.clear();
    for (int i = 0; i < n && i < (int)data.size(); i++) {
        w.push_back(data[i].weight);
        v.push_back(data[i].value);
    }
}

bool ukurPasangan(const string& skenario, const vector<int>& w, const vector<int>& v, int W) {
    Baris a = ukur(skenario, ITERATIF, w, v, W);
    Baris b = ukur(skenario, REKURSIF, w, v, W);
    cetak(a);
    cetak(b);
    hasil.push_back(a);
    hasil.push_back(b);
    if (a.nilai != b.nilai) {
        cout << "  [PERINGATAN] Hasil iteratif dan rekursif BERBEDA!\n";
        return false;
    }
    return true;
}

void simpanCsv(const string& fileCsv) {
    ofstream out(fileCsv);
    out << "skenario,n,W,algoritma,rata_rata_ms,ulangan,state_dikunjungi,nilai_optimal\n";
    out << fixed << setprecision(6);
    for (const Baris& b : hasil) {
        out << b.skenario << "," << b.n << "," << b.W << "," << b.algoritma << ","
            << b.rataMs << "," << b.ulangan << "," << b.state << "," << b.nilai << "\n";
    }
}

void runFullBenchmark(const vector<Customer>& data, const string& fileCsv) {
    int N = data.size();
    hasil.clear();
    bool semuaSama = true;
    vector<int> w, v;

    vector<int> daftarN = {1, 10, 20, 50, 100, 250, 500, 1000, 1500,
                           2000, 2500, 3000, 3500, 4000, 4500, 5000};
    if (N > daftarN.back()) daftarN.push_back(N);      // tambah n penuh (5534)
    vector<int> daftarW = {1, 10, 20, 50, 100, 250, 500, 1000, 1500,
                           2000, 2500, 3000, 3500, 4000, 4500, 5000};
    const int W_TETAP = 1000;
    const int N_TETAP = min(2000, N);

    cout << "\n[A] Variasi n (W = " << W_TETAP << ", data asli)\n";
    for (int n : daftarN) {
        if (n > N) break;
        ambilData(data, n, w, v);
        if (!ukurPasangan("A_variasi_n", w, v, W_TETAP)) semuaSama = false;
    }

    cout << "\n[B] Variasi W (n = " << N_TETAP << ", data asli)\n";
    ambilData(data, N_TETAP, w, v);
    for (int W : daftarW) {
        if (!ukurPasangan("B_variasi_W", w, v, W)) semuaSama = false;
    }

    cout << "\n[C] Best case (semua weight = W + 1)\n";
    for (int n : daftarN) {
        if (n > N) break;
        ambilData(data, n, w, v);
        for (int i = 0; i < n; i++) w[i] = W_TETAP + 1;
        if (!ukurPasangan("C_best_case", w, v, W_TETAP)) semuaSama = false;
    }

    cout << "\n[D] Worst case (weight acak 1-5)\n";
    mt19937 rng(2025);
    uniform_int_distribution<int> acak(1, 5);
    for (int n : daftarN) {
        if (n > N) break;
        ambilData(data, n, w, v);
        for (int i = 0; i < n; i++) w[i] = acak(rng);
        if (!ukurPasangan("D_worst_case", w, v, W_TETAP)) semuaSama = false;
    }

    cout << "\n[E] Rekursif tanpa memo vs memo vs iteratif (W = " << W_TETAP << ")\n";
    for (int n = 1; n <= 40 && n <= N; n++) {
        ambilData(data, n, w, v);
        Baris a = ukur("E_tanpa_memo", NAIF, w, v, W_TETAP);
        Baris b = ukur("E_tanpa_memo", REKURSIF, w, v, W_TETAP);
        Baris c = ukur("E_tanpa_memo", ITERATIF, w, v, W_TETAP);
        cetak(a);
        cetak(b);
        cetak(c);
        hasil.push_back(a);
        hasil.push_back(b);
        hasil.push_back(c);
        if (a.nilai != b.nilai || b.nilai != c.nilai) semuaSama = false;
        if (a.rataMs > 1000) {
            cout << "  (tanpa memo sudah > 1 detik, skenario E dihentikan)\n";
            break;
        }
    }

    simpanCsv(fileCsv);
    cout << "\nHasil disimpan ke " << fileCsv << " (" << hasil.size() << " baris)\n";
    if (semuaSama) cout << "Semua hasil iteratif dan rekursif SAMA.\n";
    else           cout << "[PERINGATAN] Ada hasil yang berbeda, periksa kembali!\n";
}


void runSingleBenchmark(const vector<Customer>& data, int n, int W) {
    vector<int> w, v;
    ambilData(data, n, w, v);
    hasil.clear();
    cout << "\n";
    ukurPasangan("manual", w, v, W);
    hasil.clear();
}
