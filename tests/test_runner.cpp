#include <iostream>
#include <cassert>
#include "ip_utils.hpp"

void testIPv4Validation() {
    assert(ip_utils::isValidIPv4("192.168.1.1") == true);
    assert(ip_utils::isValidIPv4("10.0.0.255") == true);
    assert(ip_utils::isValidIPv4("256.100.1.1") == false);
    assert(ip_utils::isValidIPv4("192.168.1") == false);
    std::cout << "[OK] Тест валидации IPv4 пройден\n";
}

void testCIDRExpansion() {
    auto hosts24 = ip_utils::expandCIDR("192.168.0.0/24");
    assert(hosts24.size() == 254);
    assert(hosts24.front() == "192.168.0.1");
    assert(hosts24.back() == "192.168.0.254");

    auto single = ip_utils::expandCIDR("127.0.0.1");
    assert(single.size() == 1);
    std::cout << "[OK] Тест развертывания масок CIDR пройден\n";
}

void testPortParser() {
    auto ports = port_utils::parsePorts("80,22,100-102,80");
    assert(ports.size() == 5);
    assert(ports[0] == 22);
    assert(ports[1] == 80);
    assert(ports[2] == 100);
    assert(ports[4] == 102);
    std::cout << "[OK] Тест парсера портов пройден\n";
}

int main() {
    testIPv4Validation();
    testCIDRExpansion();
    testPortParser();
    std::cout << "Все модульные тесты успешно пройдены!\n";
    return 0;
}

// Дополнительная проверка граничных значений портов
void testServiceLookup() {
    assert(port_utils::getServiceName(22) == "SSH");
    assert(port_utils::getServiceName(443) == "HTTPS");
    assert(port_utils::getServiceName(54321) == "Unknown");
}
