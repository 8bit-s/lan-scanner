#include "exporter.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>

namespace exporter {

void printConsoleReport(const std::vector<HostResult>& results, bool only_open, double elapsed_sec) {
    std::cout << "\n====================================================================\n";
    std::cout << std::left << std::setw(18) << "IP-АДРЕС"
              << std::setw(24) << "ИМЯ ХОСТА"
              << std::setw(10) << "ПОРТ"
              << std::setw(14) << "СЕРВИС"
              << "СТАТУС\n";
    std::cout << "====================================================================\n";

    int active_hosts = 0;
    int open_ports_total = 0;

    for (const auto& host : results) {
        if (only_open && !host.has_open_ports()) continue;
        if (host.has_open_ports()) active_hosts++;

        for (const auto& p : host.ports) {
            if (only_open && !p.is_open) continue;
            if (p.is_open) open_ports_total++;

            std::string status = p.is_open ? "\033[32mОТКРЫТ\033[0m" : "\033[90mЗАКРЫТ\033[0m";
            std::cout << std::left << std::setw(18) << host.ip
                      << std::setw(24) << host.hostname
                      << std::setw(10) << p.port
                      << std::setw(14) << p.service
                      << status << "\n";
        }
    }

    std::cout << "====================================================================\n";
    std::cout << "Сканирование завершено за " << std::fixed << std::setprecision(2) << elapsed_sec << " сек. "
              << "| Активных хостов: " << active_hosts
              << " | Открытых портов: " << open_ports_total << "\n";
}

void exportToCSV(const std::vector<HostResult>& results, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для записи CSV: " + filename);
    }
    file << "IP,Hostname,Port,Service,Status\n";
    for (const auto& host : results) {
        for (const auto& p : host.ports) {
            file << host.ip << ","
                 << host.hostname << ","
                 << p.port << ","
                 << p.service << ","
                 << (p.is_open ? "OPEN" : "CLOSED") << "\n";
        }
    }
}

void exportToJSON(const std::vector<HostResult>& results, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для записи JSON: " + filename);
    }
    file << "[\n";
    for (size_t i = 0; i < results.size(); ++i) {
        const auto& host = results[i];
        file << "  {\n"
             << "    \"ip\": \"" << host.ip << "\",\n"
             << "    \"hostname\": \"" << host.hostname << "\",\n"
             << "    \"ports\": [\n";
        for (size_t j = 0; j < host.ports.size(); ++j) {
            const auto& p = host.ports[j];
            file << "      {\"port\": " << p.port
                 << ", \"service\": \"" << p.service
                 << "\", \"open\": " << (p.is_open ? "true" : "false") << "}"
                 << (j + 1 < host.ports.size() ? "," : "") << "\n";
        }
        file << "    ]\n  }" << (i + 1 < results.size() ? "," : "") << "\n";
    }
    file << "]\n";
}

}
