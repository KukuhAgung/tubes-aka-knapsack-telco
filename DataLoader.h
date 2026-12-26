#ifndef DATALOADER_H
#define DATALOADER_H

// =====================================================================
//  DataLoader.h  -  HEADER BERSAMA (isi dikunci, lihat FSD bagian 4.2)
//  Implementasi (DataLoader.cpp) dikerjakan oleh Anggota 2.
// =====================================================================

#include <string>
#include <vector>
#include "Customer.h"

// Ringkasan proses pembersihan data.
struct LoadStats {
    int totalRows = 0;       // baris data tanpa header
    int missingMonthly = 0;  // dibuang: MonthlyCharges kosong
    int invalidTotal = 0;    // dibuang: TotalCharges kosong/spasi
    int usedRows = 0;        // baris valid
    int churnYes = 0;        // baris valid dengan Churn = Yes
};

// true jika file terbaca dan keempat kolom ditemukan; pesan galat ke errorMsg.
bool loadCustomers(const std::string& path, std::vector<Customer>& out,
                   LoadStats& stats, std::string& errorMsg);

// Mencari fileName di "", "data/", "../", "../../", "../../../". "" jika tidak ada.
std::string findDatasetPath(const std::string& fileName);

#endif
