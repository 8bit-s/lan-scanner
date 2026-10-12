#include "ip_utils.hpp"
#include <arpa/inet.h>
#include <sstream>
#include <stdexcept>

namespace ip_utils {

bool isValidIPv4(const std::string& ip) {
    struct sockaddr_in sa;
    return inet_pton(AF_INET, ip.c_str(), &(sa.sin_addr)) == 1;
}

uint32_t ipToUint(const std::string& ip) {
    struct in_addr addr;
    if (inet_pton(AF_INET, ip.c_str(), &addr) != 1) {
        throw std::invalid_argument("Некорректный формат IPv4: " + ip);
    }
    return ntohl(addr.s_addr);
}

std::string uintToIp(uint32_t ip) {
    struct in_addr addr;
    addr.s_addr = htonl(ip);
    char str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &addr, str, INET_ADDRSTRLEN);
    return std::string(str);
}

std::vector<std::string> expandCIDR(const std::string& cidr) {
    std::vector<std::string> result;
    size_t slash_pos = cidr.find('/');
    
    if (slash_pos == std::string::npos) {
        if (!isValidIPv4(cidr)) {
            throw std::invalid_argument("Неверный IP-адрес: " + cidr);
        }
        result.push_back(cidr);
        return result;
    }

    std::string base_ip = cidr.substr(0, slash_pos);
    int prefix = std::stoi(cidr.substr(slash_pos + 1));

    if (!isValidIPv4(base_ip) || prefix < 0 || prefix > 32) {
        throw std::invalid_argument("Некорректная нотация CIDR: " + cidr);
    }

    uint32_t ip = ipToUint(base_ip);
    uint32_t mask = (prefix == 0) ? 0 : (~0U << (32 - prefix));
    uint32_t network = ip & mask;
    uint32_t broadcast = network | (~mask);

    if (prefix >= 31) {
        for (uint32_t curr = network; curr <= broadcast; ++curr) {
            result.push_back(uintToIp(curr));
        }
    } else {
        for (uint32_t curr = network + 1; curr < broadcast; ++curr) {
            result.push_back(uintToIp(curr));
        }
    }
    return result;
}

}
