#include "ip_utils.hpp"
#include <arpa/inet.h>
#include <sstream>
#include <stdexcept>
#include <map>
#include <algorithm>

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
    std::string prefix_str = cidr.substr(slash_pos + 1);
    if (prefix_str.empty()) {
        throw std::invalid_argument("Отсутствует маска подсети после '/': " + cidr);
    }
    int prefix = std::stoi(prefix_str);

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

namespace port_utils {

std::vector<int> parsePorts(const std::string& port_str) {
    std::vector<int> ports;
    std::stringstream ss(port_str);
    std::string item;

    while (std::getline(ss, item, ',')) {
        if (item.empty()) continue;
        size_t dash = item.find('-');
        if (dash != std::string::npos) {
            int start = std::stoi(item.substr(0, dash));
            int end = std::stoi(item.substr(dash + 1));
            if (start < 1 || end > 65535 || start > end) {
                throw std::invalid_argument("Некорректный диапазон портов: " + item);
            }
            for (int p = start; p <= end; ++p) {
                ports.push_back(p);
            }
        } else {
            int p = std::stoi(item);
            if (p < 1 || p > 65535) {
                throw std::invalid_argument("Порт вне допустимого диапазона (1-65535): " + item);
            }
            ports.push_back(p);
        }
    }
    std::sort(ports.begin(), ports.end());
    ports.erase(std::unique(ports.begin(), ports.end()), ports.end());
    return ports;
}

std::string getServiceName(int port) {
    static const std::map<int, std::string> services = {
        {21, "FTP"}, {22, "SSH"}, {23, "Telnet"}, {25, "SMTP"},
        {53, "DNS"}, {80, "HTTP"}, {110, "POP3"}, {139, "NetBIOS"},
        {143, "IMAP"}, {443, "HTTPS"}, {445, "SMB"}, {3306, "MySQL"},
        {3389, "RDP"}, {5432, "PostgreSQL"}, {6379, "Redis"}, {8080, "HTTP-Proxy"}, {9100, "JetDirect (Printer)"}
    };
    auto it = services.find(port);
    return (it != services.end()) ? it->second : "Unknown";
}

}
