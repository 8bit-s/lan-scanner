#include "scanner.hpp"
#include "ip_utils.hpp"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <future>
#include <algorithm>

namespace scanner {

bool checkPort(const std::string& ip, int port, int timeout_ms) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return false;

    int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);

    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);

    int res = connect(sock, (struct sockaddr*)&addr, sizeof(addr));
    if (res == 0) {
        close(sock);
        return true;
    }

    struct pollfd pfd{};
    pfd.fd = sock;
    pfd.events = POLLOUT;

    int poll_res = poll(&pfd, 1, timeout_ms);
    bool is_open = false;

    if (poll_res > 0 && (pfd.revents & POLLOUT)) {
        int so_error = 0;
        socklen_t len = sizeof(so_error);
        getsockopt(sock, SOL_SOCKET, SO_ERROR, &so_error, &len);
        if (so_error == 0) {
            is_open = true;
        }
    }

    close(sock);
    return is_open;
}

std::string resolveHostname(const std::string& ip) {
    struct sockaddr_in sa{};
    sa.sin_family = AF_INET;
    inet_pton(AF_INET, ip.c_str(), &sa.sin_addr);

    char host[NI_MAXHOST];
    if (getnameinfo((struct sockaddr*)&sa, sizeof(sa), host, sizeof(host), nullptr, 0, NI_NAMEREQD) == 0) {
        return std::string(host);
    }
    return "—";
}

std::vector<HostResult> scanNetwork(const std::vector<std::string>& hosts, const ScanConfig& config) {
    std::vector<HostResult> results;
    size_t batch_size = static_cast<size_t>(std::max(1, config.max_threads));

    for (size_t i = 0; i < hosts.size(); i += batch_size) {
        std::vector<std::future<HostResult>> futures;
        size_t end = std::min(i + batch_size, hosts.size());

        for (size_t j = i; j < end; ++j) {
            const std::string& ip = hosts[j];
            futures.push_back(std::async(std::launch::async, [ip, &config]() {
                HostResult hr;
                hr.ip = ip;
                for (int port : config.ports) {
                    bool open = checkPort(ip, port, config.timeout_ms);
                    hr.ports.push_back({port, open, port_utils::getServiceName(port)});
                }
                if (hr.has_open_ports()) {
                    hr.hostname = resolveHostname(ip);
                } else {
                    hr.hostname = "—";
                }
                return hr;
            }));
        }

        for (auto& f : futures) {
            results.push_back(f.get());
        }
    }
    return results;
}

}
