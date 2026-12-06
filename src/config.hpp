#pragma once
#include <string>
#include <vector>

struct ScanConfig {
    std::string target_cidr;
    std::vector<int> ports = {21, 22, 23, 25, 53, 80, 110, 139, 443, 445, 3306, 3389, 8080};
    int timeout_ms = 300;
    int max_threads = 32;
    bool only_open = false;
    std::string output_file = "";

    static std::vector<int> getTop20Ports() {
        return {21, 22, 23, 25, 53, 80, 110, 111, 135, 139, 143, 443, 445, 993, 995, 1723, 3306, 3389, 5900, 8080};
    }
};
