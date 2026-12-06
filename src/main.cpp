#include <iostream>
#include <string>
#include <chrono>
#include <exception>
#include "config.hpp"
#include "ip_utils.hpp"
#include "scanner.hpp"
#include "exporter.hpp"

void printHelp() {
    std::cout << "LAN Scanner — консольный сканер локальной сети (C++17)\n"
              << "Использование: lan-scanner <подсеть/IP> [опции]\n\n"
              << "Опции:\n"
              << "  -h, --help          Показать справку\n"
              << "  -v, --version       Показать версию\n"
              << "  -p <порты>          Порты через запятую или диапазон (напр. 22,80,443 или 1-1000)\n"
              << "  --top-ports         Сканировать топ-20 популярных TCP-портов\n"
              << "  -t <мс>             Таймаут соединения в мс (по умолчанию: 300)\n"
              << "  --threads <число>   Максимум потоков (по умолчанию: 32)\n"
              << "  --only-open         Выводить только открытые порты\n"
              << "  -o <файл>           Сохранить отчет в .csv или .json\n";
}

ScanConfig parseArgs(int argc, char* argv[]) {
    ScanConfig config;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printHelp();
            exit(0);
        } else if (arg == "-v" || arg == "--version") {
            std::cout << "LAN Scanner v1.0.0\n";
            exit(0);
        } else if (arg == "--only-open") {
            config.only_open = true;
        } else if (arg == "--top-ports") {
            config.ports = ScanConfig::getTop20Ports();
        } else if (arg == "-p" && i + 1 < argc) {
            config.ports = port_utils::parsePorts(argv[++i]);
        } else if (arg == "-t" && i + 1 < argc) {
            config.timeout_ms = std::stoi(argv[++i]);
            if (config.timeout_ms <= 0) throw std::invalid_argument("Таймаут должен быть больше 0 мс.");
        } else if (arg == "--threads" && i + 1 < argc) {
            config.max_threads = std::stoi(argv[++i]);
            if (config.max_threads < 1 || config.max_threads > 256) {
                throw std::invalid_argument("Число потоков должно быть от 1 до 256.");
            }
        } else if (arg == "-o" && i + 1 < argc) {
            config.output_file = argv[++i];
        } else if (arg[0] != '-' && config.target_cidr.empty()) {
            config.target_cidr = arg;
        } else {
            throw std::invalid_argument("Неизвестный или неполный аргумент: " + arg);
        }
    }
    if (config.target_cidr.empty()) {
        throw std::invalid_argument("Не указан целевой IP-адрес или подсеть CIDR.");
    }
    return config;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp();
        return 1;
    }

    try {
        ScanConfig config = parseArgs(argc, argv);
        auto hosts = ip_utils::expandCIDR(config.target_cidr);

        std::cout << "Запуск сканирования: " << config.target_cidr
                  << " (хостов: " << hosts.size()
                  << ", портов: " << config.ports.size()
                  << ", потоков: " << config.max_threads << ")...\n";

        auto start_time = std::chrono::steady_clock::now();
        auto results = scanner::scanNetwork(hosts, config);
        auto end_time = std::chrono::steady_clock::now();

        double elapsed = std::chrono::duration<double>(end_time - start_time).count();
        exporter::printConsoleReport(results, config.only_open, elapsed);

        if (!config.output_file.empty()) {
            if (config.output_file.size() >= 5 && config.output_file.substr(config.output_file.size() - 5) == ".json") {
                exporter::exportToJSON(results, config.output_file);
                std::cout << "Отчет сохранен в JSON: " << config.output_file << "\n";
            } else {
                exporter::exportToCSV(results, config.output_file);
                std::cout << "Отчет сохранен в CSV: " << config.output_file << "\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "[Ошибка] " << e.what() << "\nИспользуйте --help для справки.\n";
        return 1;
    }
    return 0;
}
