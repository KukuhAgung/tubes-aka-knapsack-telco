#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <string>
#include <vector>
#include <limits>

#include "Customer.h"
#include "DataLoader.h"
#include "Knapsack.h"
#include "UjiKebenaran.h"
#include "Benchmark.h"

using namespace std;

const string NAMA_DATASET = "telco_data.csv";
const double BATAS_MB = 600.0;

vector<Customer> semuaPelanggan;
vector<Customer> pelangganChurn;
LoadStats stats;


int bacaAngka(const string& pesan, int bawah, int atas) {
    while (true) {
        cout << pesan;
        long long x;
        if (cin >> x && x >= bawah && x <= atas) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return (int)x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Input tidak valid. Masukkan angka " << bawah << " - " << atas << ".\n";
    }
}

void tungguEnter() {
    cout << "\nTekan ENTER untuk kembali ke menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void garis() {
    cout << string(64, '=') << "\n";
}

bool memoriCukup(int n, int W) {
    double mb = estimateTableBytes(n, W) / (1024.0 * 1024.0);
    if (mb > BATAS_MB) {
        cout << "  Ditolak: tabel DP butuh sekitar " << fixed << setprecision(0) << mb
             << " MB (batas " << BATAS_MB << " MB). Perkecil n atau W.\n";
        return false;
    }
    return true;
}

void pisahkan(const vector<Customer>& data, vector<int>& w, vector<int>& v) {
    w.clear();
    v.clear();
    for (const Customer& c : data) {
        w.push_back(c.weight);
        v.push_back(c.value);
    }
}


void menuInfoDataset() {
    garis();
    cout << "INFO DATASET DAN PREPROCESSING\n";
    garis();
    cout << "Total baris data                : " << stats.totalRows << "\n"
         << "Dibuang (MonthlyCharges kosong) : " << stats.missingMonthly << "\n"
         << "Dibuang (TotalCharges kosong)   : " << stats.invalidTotal << "\n"
         << "Baris valid dipakai             : " << stats.usedRows << "\n"
         << "  - Churn = Yes                 : " << stats.churnYes << "\n"
         << "  - Churn = No                  : " << stats.usedRows - stats.churnYes << "\n\n";

    long long totalW = 0, totalV = 0;
    int minW = 1000000, maxW = 0;
    for (const Customer& c : pelangganChurn) {
        totalW += c.weight;
        totalV += c.value;
        minW = min(minW, c.weight);
        maxW = max(maxW, c.weight);
    }
    cout << "Pemodelan item (pelanggan churn):\n"
         << "  weight = round(MonthlyCharges), rentang " << minW << " - " << maxW << " USD\n"
         << "  value  = round(TotalCharges)\n"
         << "  Total weight pelanggan churn : " << totalW << " USD\n"
         << "  Total value  pelanggan churn : " << totalV << " USD\n\n";

    cout << "5 pelanggan churn pertama:\n";
    cout << "  " << left << setw(12) << "customerID" << right
         << setw(10) << "Monthly" << setw(10) << "Total"
         << setw(8) << "weight" << setw(8) << "value" << "\n";
    for (int i = 0; i < (int)pelangganChurn.size() && i < 5; i++) {
        const Customer& c = pelangganChurn[i];
        cout << "  " << left << setw(12) << c.id << right << fixed << setprecision(2)
             << setw(10) << c.monthly << setw(10) << c.total
             << setw(8) << c.weight << setw(8) << c.value << "\n";
    }
    tungguEnter();
}


KnapsackResult jalankanStudiKasus(const string& nama, bool iteratif,
                                  const vector<int>& w, const vector<int>& v, int W) {
    auto mulai = chrono::steady_clock::now();
    KnapsackResult r;
    if (iteratif) r = knapsackIterative(w, v, W);
    else          r = knapsackRecursiveMemo(w, v, W);
    auto selesai = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(selesai - mulai).count();

    cout << "\n[" << nama << "]\n"
         << "  Waktu eksekusi      : " << fixed << setprecision(3) << ms << " ms\n"
         << "  Subproblem dihitung : " << r.statesVisited << "\n"
         << "  Nilai optimal       : " << r.bestValue << " USD\n";
    return r;
}

void menuStudiKasus() {
    garis();
    cout << "STUDI KASUS: ALOKASI ANGGARAN RETENSI\n";
    garis();
    cout << "Kandidat pelanggan:\n"
         << "  1. Hanya pelanggan Churn = Yes (" << pelangganChurn.size() << " orang)\n"
         << "  2. Semua pelanggan valid      (" << semuaPelanggan.size() << " orang)\n";
    int pilihan = bacaAngka("Pilih (1/2): ", 1, 2);
    const vector<Customer>& data = (pilihan == 1) ? pelangganChurn : semuaPelanggan;
    int n = data.size();

    int W = bacaAngka("Anggaran retensi W (USD, 1 - 100000): ", 1, 100000);
    if (!memoriCukup(n, W)) {
        tungguEnter();
        return;
    }

    cout << "Algoritma:\n"
         << "  1. Iteratif (bottom-up)\n"
         << "  2. Rekursif (top-down dengan memo)\n"
         << "  3. Keduanya\n";
    int alg = bacaAngka("Pilih (1/2/3): ", 1, 3);

    vector<int> w, v;
    pisahkan(data, w, v);

    KnapsackResult hasil, hasilIteratif;
    if (alg == 1 || alg == 3) {
        hasilIteratif = jalankanStudiKasus("ITERATIF", true, w, v, W);
        hasil = hasilIteratif;
    }
    if (alg == 2 || alg == 3) {
        hasil = jalankanStudiKasus("REKURSIF", false, w, v, W);
    }
    if (alg == 3) {
        cout << "\nPemeriksaan: hasil kedua versi "
             << (hasilIteratif.bestValue == hasil.bestValue ? "SAMA" : "BERBEDA!") << "\n";
    }

    cout << "\nRingkasan keputusan:\n"
         << "  Pelanggan diintervensi : " << hasil.chosen.size() << " dari " << n << "\n"
         << "  Total biaya intervensi : " << hasil.totalWeight << " / " << W << " USD\n"
         << "  Total nilai pelanggan  : " << hasil.bestValue << " USD\n";

    cout << "\n10 pelanggan terpilih pertama:\n";
    for (int k = 0; k < (int)hasil.chosen.size() && k < 10; k++) {
        const Customer& c = data[hasil.chosen[k]];
        cout << "  " << left << setw(12) << c.id << right
             << " biaya=" << setw(4) << c.weight << "  nilai=" << c.value << "\n";
    }

    int simpan = bacaAngka("\nSimpan ke hasil_studi_kasus.csv? (1 = ya, 0 = tidak): ", 0, 1);
    if (simpan == 1) {
        ofstream out("hasil_studi_kasus.csv");
        out << "customerID,MonthlyCharges,TotalCharges,biaya_intervensi,nilai\n";
        out << fixed << setprecision(2);
        for (int idx : hasil.chosen) {
            const Customer& c = data[idx];
            out << c.id << "," << c.monthly << "," << c.total << ","
                << c.weight << "," << c.value << "\n";
        }
        cout << "  Tersimpan (" << hasil.chosen.size() << " pelanggan).\n";
    }
    tungguEnter();
}


void menuUjiKebenaran() {
    garis();
    cout << "UJI KEBENARAN ALGORITMA\n";
    garis();
    bool lulus = runCorrectnessTests(pelangganChurn);
    cout << "\nKesimpulan: " << (lulus ? "SEMUA UJI LULUS" : "ADA UJI YANG GAGAL") << "\n";
    tungguEnter();
}


void menuBenchmarkLengkap() {
    garis();
    cout << "BENCHMARK LENGKAP (skenario A-E)\n";
    garis();
    cout << "Data: semua pelanggan valid (n maks = " << semuaPelanggan.size() << ").\n"
         << "Proses ini bisa memakan waktu beberapa menit. Pastikan build = Release.\n";
    runFullBenchmark(semuaPelanggan, "hasil_benchmark.csv");
    tungguEnter();
}

void menuBenchmarkManual() {
    garis();
    cout << "BENCHMARK MANUAL\n";
    garis();
    int N = semuaPelanggan.size();
    int n = bacaAngka("Jumlah pelanggan n (1 - " + to_string(N) + "): ", 1, N);
    int W = bacaAngka("Anggaran W (1 - 100000): ", 1, 100000);
    if (memoriCukup(n, W)) {
        runSingleBenchmark(semuaPelanggan, n, W);
    }
    tungguEnter();
}


int main() {
    string path = findDatasetPath(NAMA_DATASET);
    while (true) {
        string pesanGalat;
        if (path != "" && loadCustomers(path, semuaPelanggan, stats, pesanGalat)) break;
        if (pesanGalat != "") cout << pesanGalat << "\n";
        cout << "Dataset " << NAMA_DATASET << " tidak ditemukan.\n"
             << "Masukkan path lengkap file CSV (ketik q untuk keluar): ";
        getline(cin, path);
        if (path == "q" || path == "Q") return 0;
    }
    for (const Customer& c : semuaPelanggan) {
        if (c.churn) pelangganChurn.push_back(c);
    }

    while (true) {
        garis();
        cout << " 0/1 KNAPSACK - ALOKASI ANGGARAN RETENSI PELANGGAN TELCO\n"
             << " Dynamic Programming: Iteratif vs Rekursif\n";
        garis();
        cout << " Dataset: " << path << " (" << semuaPelanggan.size() << " baris valid)\n\n"
             << " 1. Info dataset dan preprocessing\n"
             << " 2. Studi kasus (input anggaran)\n"
             << " 3. Uji kebenaran algoritma\n"
             << " 4. Benchmark lengkap -> hasil_benchmark.csv\n"
             << " 5. Benchmark manual (n dan W sendiri)\n"
             << " 0. Keluar\n";
        int menu = bacaAngka("Pilih menu: ", 0, 5);
        if (menu == 1) menuInfoDataset();
        else if (menu == 2) menuStudiKasus();
        else if (menu == 3) menuUjiKebenaran();
        else if (menu == 4) menuBenchmarkLengkap();
        else if (menu == 5) menuBenchmarkManual();
        else {
            cout << "Terima kasih.\n";
            return 0;
        }
    }
}
