#ifndef UJIKEBENARAN_H
#define UJIKEBENARAN_H

#include <vector>
#include "Customer.h"

// Menjalankan FR-08: contoh manual + tabel K, 500 uji acak vs brute force,
// dan data asli pelanggan churn (W = 100, 1000, 3000). Mencetak hasil ke konsol.
// Mengembalikan true jika semua uji lulus.
bool runCorrectnessTests(const std::vector<Customer>& churnCustomers);

#endif
