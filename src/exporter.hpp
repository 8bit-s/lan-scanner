#pragma once
#include <string>
#include <vector>
#include "scanner.hpp"

namespace exporter {
    void printConsoleReport(const std::vector<HostResult>& results, bool only_open, double elapsed_sec);
    void exportToCSV(const std::vector<HostResult>& results, const std::string& filename);
    void exportToJSON(const std::vector<HostResult>& results, const std::string& filename);
}
