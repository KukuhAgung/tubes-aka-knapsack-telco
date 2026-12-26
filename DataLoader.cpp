#include "DataLoader.h"

#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cmath>
#include <algorithm>

using namespace std;

static string rapikan(const string& s) {
    const string kosong = " \t\r\n";
    size_t awal = s.find_first_not_of(kosong);
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(kosong);
    return s.substr(awal, akhir - awal + 1);
}


static vector<string> pecahBaris(const string& baris) {
    vector<string> kolom;
    stringstream ss(baris);
    string sel;
    while (getline(ss, sel, ',')) {
        kolom.push_back(sel);
    }
    if (!baris.empty() && baris.back() == ',') {
        kolom.push_back("");
    }
    return kolom;
}


static bool keAngka(const string& teks, double& hasil) {
    string t = rapikan(teks);
    if (t.empty()) return false;

    char* sisa = nullptr;
    double x = strtod(t.c_str(), &sisa);
    if (sisa == t.c_str() || *sisa != '\0') return false;
    if (!isfinite(x)) return false;

    hasil = x;
    return true;
}

static string ambilKolom(const vector<string>& kolom, int idx) {
    if (idx < (int)kolom.size()) return kolom[idx];
    return "";
}

static bool fileAda(const string& path) {
    ifstream f(path);
    return f.good();
}

string findDatasetPath(const string& fileName) {
    const string folder[] = {"", "data/", "../", "../../", "../../../"};
    for (const string& f : folder) {
        if (fileAda(f + fileName)) return f + fileName;
    }
    return "";
}

bool loadCustomers(const string& path, vector<Customer>& out,
                   LoadStats& stats, string& errorMsg) {
    out.clear();
    stats = LoadStats();
    errorMsg = "";

    ifstream file(path);
    if (!file.is_open()) {
        errorMsg = "Gagal membuka file CSV: " + path;
        return false;
    }

    string baris;
    if (!getline(file, baris)) {
        errorMsg = "File CSV kosong atau tidak memiliki header.";
        return false;
    }
    vector<string> header = pecahBaris(baris);
    int iId = -1, iMonthly = -1, iTotal = -1, iChurn = -1;
    for (int i = 0; i < (int)header.size(); i++) {
        string h = rapikan(header[i]);
        if (h == "customerID")          iId = i;
        else if (h == "MonthlyCharges") iMonthly = i;
        else if (h == "TotalCharges")   iTotal = i;
        else if (h == "Churn")          iChurn = i;
    }
    if (iId < 0 || iMonthly < 0 || iTotal < 0 || iChurn < 0) {
        errorMsg = "Kolom wajib tidak lengkap (perlu customerID, MonthlyCharges, TotalCharges, Churn).";
        return false;
    }


    while (getline(file, baris)) {
        if (rapikan(baris).empty()) continue;
        stats.totalRows++;
        vector<string> kolom = pecahBaris(baris);

        double monthly, total;
        if (!keAngka(ambilKolom(kolom, iMonthly), monthly)) {
            stats.missingMonthly++;
            continue;
        }
        if (!keAngka(ambilKolom(kolom, iTotal), total)) {
            stats.invalidTotal++;
            continue;
        }

        Customer c;
        c.id = rapikan(ambilKolom(kolom, iId));
        c.monthly = monthly;
        c.total = total;
        c.churn = (rapikan(ambilKolom(kolom, iChurn)) == "Yes");
        c.weight = (int)max(1L, lround(monthly));
        c.value = (int)lround(total);

        out.push_back(c);
        stats.usedRows++;
        if (c.churn) stats.churnYes++;
    }
    return true;
}
