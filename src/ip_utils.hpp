#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace ip_utils {
    bool isValidIPv4(const std::string& ip);
    uint32_t ipToUint(const std::string& ip);
    std::string uintToIp(uint32_t ip);
    std::vector<std::string> expandCIDR(const std::string& cidr);
}

namespace port_utils {
    std::vector<int> parsePorts(const std::string& port_str);
    std::string getServiceName(int port);
}
