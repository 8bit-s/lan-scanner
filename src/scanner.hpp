#pragma once
#include <string>
#include <vector>
#include "config.hpp"

struct PortResult {
    int port;
    bool is_open;
    std::string service;
};

struct HostResult {
    std::string ip;
    std::string hostname;
    std::vector<PortResult> ports;
    bool has_open_ports() const {
        for (const auto& p : ports) {
            if (p.is_open) return true;
        }
        return false;
    }
};

namespace scanner {
    bool checkPort(const std::string& ip, int port, int timeout_ms);
    std::string resolveHostname(const std::string& ip);
    std::vector<HostResult> scanNetwork(const std::vector<std::string>& hosts, const ScanConfig& config);
}
