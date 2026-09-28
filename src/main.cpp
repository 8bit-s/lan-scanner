#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "LAN Scanner v1.0 — инициализация..." << std::endl;
    if (argc < 2) {
        std::cerr << "Ошибка: укажите подсеть для сканирования (например, 192.168.1.0/24)" << std::endl;
        return 1;
    }
    std::cout << "Целевой диапазон: " << argv[1] << std::endl;
    return 0;
}
