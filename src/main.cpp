#include <iostream>
#include <string>
#include "config.hpp"

void printHelp() {
    std::cout << "Использование: lan-scanner <подсеть/IP> [опции]\n\n"
              << "Опции:\n"
              << "  -h, --help          Показать эту справку\n"
              << "  -v, --version       Показать версию программы\n"
              << "  -p <порты>          Список или диапазон портов (напр. 22,80,100-200)\n"
              << "  -t <мс>             Таймаут подключения в миллисекундах (по умолчанию 300)\n"
              << "  --only-open         Показывать только открытые порты\n"
              << "  -o <файл>           Сохранить отчет в файл (.csv или .json)\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp();
        return 1;
    }

    std::string first_arg = argv[1];
    if (first_arg == "-h" || first_arg == "--help") {
        printHelp();
        return 0;
    }
    if (first_arg == "-v" || first_arg == "--version") {
        std::cout << "LAN Scanner версия 1.0.0 (C++17)\n";
        return 0;
    }

    ScanConfig config;
    config.target_cidr = first_arg;
    std::cout << "Подготовка к сканированию: " << config.target_cidr << "\n";
    return 0;
}
