#ifndef CUSTOMER_H
#define CUSTOMER_H

// =====================================================================
//  Customer.h  -  HEADER BERSAMA (isi dikunci, lihat FSD bagian 4.1)
//  Jangan diubah tanpa persetujuan kedua anggota.
// =====================================================================

#include <string>

// Satu pelanggan = satu item pada 0/1 Knapsack.
struct Customer {
    std::string id;   // customerID
    double monthly;   // MonthlyCharges asli
    double total;     // TotalCharges asli
    bool churn;       // Churn == "Yes"
    int weight;       // lround(monthly), minimal 1  -> biaya intervensi
    int value;        // lround(total)               -> nilai pelanggan
};

#endif
