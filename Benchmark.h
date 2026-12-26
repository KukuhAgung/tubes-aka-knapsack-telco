#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <vector>
#include "Customer.h"


void runFullBenchmark(const std::vector<Customer>& data, const std::string& fileCsv);
void runSingleBenchmark(const std::vector<Customer>& data, int n, int W);

#endif
