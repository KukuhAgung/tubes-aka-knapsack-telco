# Alokasi Anggaran Retensi Pelanggan Telco sebagai 0/1 Knapsack

Tugas Besar Analisis Kompleksitas Algoritma, S1 Sains Data, Universitas Telkom.

Program konsol C++17 ini memilih pelanggan telco yang diberi intervensi retensi agar total nilai pelanggan maksimal tanpa melebihi anggaran W. Masalahnya diselesaikan dengan Dynamic Programming dalam dua versi, iteratif dan rekursif, lalu running time keduanya dibandingkan.

## Anggota

| Nama | NIM | Bagian |
| --- | --- | --- |
| Kukuh Agung Tri Pamuji | 103052500081 | Versi rekursif, benchmark, menu, grafik |
| Thalita Naomy Sitepu | 103052530005 | Pembacaan data, versi iteratif, uji kebenaran |

## Algoritma

| Versi | File | Kompleksitas waktu |
| --- | --- | --- |
| Iteratif (bottom-up) | `KnapsackIteratif.cpp` | Θ(nW) |
| Rekursif dengan memo (top-down) | `KnapsackRekursif.cpp` | Θ(nW) |
| Rekursif tanpa memo (pembanding) | `KnapsackRekursif.cpp` | Θ(2^n) pada worst case |

## Cara menjalankan

### Code::Blocks

1. Buka `KnapsackTelco.cbp`.
2. Pilih target **Release**.
3. Tekan **F9** (Build and run).

### Terminal (Windows, MinGW)

```
g++ -std=c++17 -O2 main.cpp Benchmark.cpp DataLoader.cpp KnapsackCommon.cpp KnapsackIteratif.cpp KnapsackRekursif.cpp UjiKebenaran.cpp -o KnapsackTelco.exe -Wl,--stack,268435456
KnapsackTelco.exe
```

File `telco_data.csv` harus berada di folder project.

## Menu program

1. Info dataset dan preprocessing
2. Studi kasus (input anggaran W)
3. Uji kebenaran algoritma
4. Benchmark lengkap, hasilnya disimpan ke `hasil_benchmark.csv`
5. Benchmark manual (n dan W sendiri)

## Membuat grafik

```
pip install matplotlib
python grafik.py
```

Grafik disimpan di folder `grafik/`.

## Dataset

Telco Customer Churn, Kaggle: https://www.kaggle.com/datasets/blastchar/telco-customer-churn
