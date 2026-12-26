#include <iostream>
#include <string>
#include <vector>

#include "Customer.h"
#include "DataLoader.h"

int main() {
    std::string path = findDatasetPath("telco_data.csv");
    if (path.empty()) {
        std::cout << "telco_data.csv tidak ditemukan\n";
        return 1;
    }

    std::vector<Customer> customers;
    LoadStats stats;
    std::string err;

    if (!loadCustomers(path, customers, stats, err)) {
        std::cout << "Error: " << err << "\n";
        return 1;
    }

    std::cout << "totalRows=" << stats.totalRows
              << " missingMonthly=" << stats.missingMonthly
              << " invalidTotal=" << stats.invalidTotal
              << " usedRows=" << stats.usedRows
              << " churnYes=" << stats.churnYes << "\n";

    for (const auto& c : customers) {
        if (c.churn) {
            std::cout << "Churn pertama: " << c.id
                      << " monthly=" << c.monthly
                      << " total=" << c.total
                      << " weight=" << c.weight
                      << " value=" << c.value << "\n";
            break;
        }
    }
    return 0;
}
